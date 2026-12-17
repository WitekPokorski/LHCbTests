#include "RichTbG4OpBoundaryProcess.hh"

#include "G4GeometryTolerance.hh"
#include "G4Material.hh"
#include "G4MaterialPropertiesTable.hh"
#include "G4Navigator.hh"
#include "G4ParallelWorldProcess.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4TransportationManager.hh"
#include "G4ios.hh"
#include "RichTbMiscNames.hh"

#include <cmath>

RichTbG4OpBoundaryProcess::RichTbG4OpBoundaryProcess(const G4String &processName)
    : G4OpBoundaryProcess(processName) {}

G4OpBoundaryProcessStatus RichTbG4OpBoundaryProcess::GetStatus() const {
  return fStatusOverridden ? fRichTbStatus : G4OpBoundaryProcess::GetStatus();
}

void RichTbG4OpBoundaryProcess::KillPhoton() {
  aParticleChange.ProposeTrackStatus(fStopAndKill);
  aParticleChange.ProposeLocalEnergyDeposit(0.);
  fStatusOverridden = true;
  fRichTbStatus = Absorption;
}

G4VParticleChange *RichTbG4OpBoundaryProcess::PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) {
  fStatusOverridden = false;

  const G4StepPoint *pre = aStep.GetPreStepPoint();
  const G4StepPoint *post = aStep.GetPostStepPoint();
  const G4bool atBoundary = (post->GetStepStatus() == fGeomBoundary);
  const G4int stepNum = aTrack.GetCurrentStepNumber();

  // Kill photons that have done a very large number of steps.
  if (atBoundary && stepNum > fMaxPhotStepNum) {
    G4cout << "killing photon at step # " << stepNum << G4endl;
    aParticleChange.Initialize(aTrack);
    KillPhoton();
    return &aParticleChange;
  }

  G4VParticleChange *change = G4OpBoundaryProcess::PostStepDoIt(aTrack, aStep);
  if (!atBoundary)
    return change;

  const G4Material *mat1 = pre->GetMaterial();
  const G4Material *mat2 = post->GetMaterial();
  const G4OpBoundaryProcessStatus status = G4OpBoundaryProcess::GetStatus();

  if (status == TotalInternalReflection) {
    // Absorb photons trapped by total internal reflection in the crystal.
    if (mat1->GetName() == CrystalMaterialName && stepNum > fMaxPhotStepNumCrystalTIR)
      KillPhoton();
  } else if (status == FresnelReflection) {
    // No Fresnel reflection at the PMT/HPD windows, photocathodes and at the
    // artificial master-volume boundaries: refract the photon instead.
    if (IsForcedTransmission(mat1, mat2) && ForceRefraction(aTrack, aStep)) {
      fStatusOverridden = true;
      fRichTbStatus = FresnelRefraction;
    }
  }

  // Protection against unphysical (non-finite) polarisation.
  if (aParticleChange.GetTrackStatus() != fStopAndKill) {
    const G4ThreeVector *pol = aParticleChange.GetPolarization();
    if (pol && !(std::isfinite(pol->x()) && std::isfinite(pol->y()) && std::isfinite(pol->z()))) {
      G4cout << " Unphysical polarization at boundary " << mat1->GetName() << " -> " << mat2->GetName() << "  "
             << *pol << G4endl;
      KillPhoton();
    }
  }

  return change;
}

G4bool RichTbG4OpBoundaryProcess::IsForcedTransmission(const G4Material *mat1, const G4Material *mat2) {
  const G4String &m1 = mat1->GetName();
  const G4String &m2 = mat2->GetName();

  // The QE values already contain the losses at these boundaries.
  if (m1 == PmtQuartzWMaterialName || m2 == PmtQuartzWMaterialName)
    return true;
  if (m1 == PmtPhCathodeMaterialName || m2 == PmtPhCathodeMaterialName)
    return true;
  if (m1 == HpdQuartzWMaterialName || m2 == HpdQuartzWMaterialName)
    return true;
  if (m1 == HpdPhCathodeMaterialName || m2 == HpdPhCathodeMaterialName)
    return true;

  // Software-created (artificial) boundaries.
  if ((m1 == NitrogenGasMaterialName && m2 == PMTSMasterMaterialName) ||
      (m1 == PMTSMasterMaterialName && m2 == NitrogenGasMaterialName))
    return true;
  if ((m1 == NitrogenGasMaterialName && m2 == HPDSMasterMaterialName) ||
      (m1 == HPDSMasterMaterialName && m2 == NitrogenGasMaterialName))
    return true;

  return false;
}

G4bool RichTbG4OpBoundaryProcess::ForceRefraction(const G4Track &aTrack, const G4Step &aStep) {
  const G4Material *mat1 = aStep.GetPreStepPoint()->GetMaterial();
  const G4Material *mat2 = aStep.GetPostStepPoint()->GetMaterial();
  const G4MaterialPropertiesTable *mpt1 = mat1->GetMaterialPropertiesTable();
  const G4MaterialPropertiesTable *mpt2 = mat2->GetMaterialPropertiesTable();
  if (!mpt1 || !mpt2)
    return false;
  G4MaterialPropertyVector *rindex1 = mpt1->GetProperty(kRINDEX);
  G4MaterialPropertyVector *rindex2 = mpt2->GetProperty(kRINDEX);
  if (!rindex1 || !rindex2)
    return false;

  const G4DynamicParticle *photon = aTrack.GetDynamicParticle();
  const G4double photonEnergy = photon->GetTotalMomentum();
  const G4ThreeVector oldMom = photon->GetMomentumDirection();
  const G4ThreeVector oldPol = photon->GetPolarization();
  const G4double n1 = rindex1->Value(photonEnergy);
  const G4double n2 = rindex2->Value(photonEnergy);

  // Surface normal pointing back into the pre-step volume, as in G4OpBoundaryProcess.
  G4bool valid = false;
  const G4int navId = G4ParallelWorldProcess::GetHypNavigatorID();
  auto iNav = G4TransportationManager::GetTransportationManager()->GetActiveNavigatorsIterator();
  G4ThreeVector normal = (iNav[navId])->GetGlobalExitNormal(aStep.GetPostStepPoint()->GetPosition(), &valid);
  if (!valid)
    return false;
  normal = -normal;
  if (oldMom * normal > 0.)
    normal = -normal;

  // Snell's law and Fresnel transmitted amplitudes (polished surface).
  const G4double tolerance = G4GeometryTolerance::GetInstance()->GetSurfaceTolerance();
  const G4double cost1 = -oldMom * normal;
  G4double sint1 = 0.;
  G4double sint2 = 0.;
  if (std::abs(cost1) < 1. - tolerance) {
    sint1 = std::sqrt(1. - cost1 * cost1);
    sint2 = sint1 * n1 / n2;
  }
  if (sint2 >= 1.)
    return false; // total internal reflection: nothing to force

  G4ThreeVector newMom = oldMom;
  G4ThreeVector newPol = oldPol;
  if (sint1 > 0.) { // oblique incidence
    const G4double cost2 = (cost1 > 0. ? 1. : -1.) * std::sqrt(1. - sint2 * sint2);
    const G4ThreeVector A_trans = oldMom.cross(normal).unit();
    const G4double E1_perp = oldPol * A_trans;
    const G4double E1_parl = (oldPol - E1_perp * A_trans).mag();
    const G4double s1 = n1 * cost1;
    const G4double E2_perp = 2. * s1 * E1_perp / (n1 * cost1 + n2 * cost2);
    const G4double E2_parl = 2. * s1 * E1_parl / (n2 * cost1 + n1 * cost2);
    const G4double E2_abs = std::sqrt(E2_perp * E2_perp + E2_parl * E2_parl);

    const G4double alpha = cost1 - cost2 * (n2 / n1);
    newMom = (oldMom + alpha * normal).unit();
    const G4ThreeVector A_paral = newMom.cross(A_trans).unit();
    newPol = ((E2_parl * A_paral + E2_perp * A_trans) / E2_abs).unit();
  }

  aParticleChange.ProposeMomentumDirection(newMom);
  aParticleChange.ProposePolarization(newPol);

  // Photon now travels in the second medium.
  if (G4MaterialPropertyVector *groupvel = mpt2->GetProperty(kGROUPVEL))
    aParticleChange.ProposeVelocity(groupvel->Value(photonEnergy));

  return true;
}
