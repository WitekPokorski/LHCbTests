#include "RichTbG4Cerenkov.hh"

#include "G4Material.hh"
#include "G4MaterialPropertiesTable.hh"
#include "G4PhysicalConstants.hh"
#include "G4Track.hh"
#include "RichTbPhotonProdHisto.hh"
#include "RichTbPhotonUserInfoAttach.hh"

#include <cfloat>
#include <cmath>

namespace {
// Materials defining this property act as Cerenkov radiators.
const char *const kRadiatorProperty = "CKVRNDX";
} // namespace

RichTbG4Cerenkov::RichTbG4Cerenkov(const G4String &processName) : G4Cerenkov(processName) {}

void RichTbG4Cerenkov::BuildPhysicsTable(const G4ParticleDefinition &aParticleType) {
  G4Cerenkov::BuildPhysicsTable(aParticleType);

  const G4MaterialTable *materials = G4Material::GetMaterialTable();
  fIsRadiator.assign(materials->size(), false);
  for (const G4Material *material : *materials) {
    const G4MaterialPropertiesTable *mpt = material->GetMaterialPropertiesTable();
    fIsRadiator[material->GetIndex()] = (mpt != nullptr && mpt->GetProperty(kRadiatorProperty) != nullptr);
  }
}

G4bool RichTbG4Cerenkov::IsRadiator(const G4Material *aMaterial) const {
  const std::size_t index = aMaterial->GetIndex();
  if (index < fIsRadiator.size())
    return fIsRadiator[index];
  const G4MaterialPropertiesTable *mpt = aMaterial->GetMaterialPropertiesTable();
  return mpt != nullptr && mpt->GetProperty(kRadiatorProperty) != nullptr;
}

G4double RichTbG4Cerenkov::PostStepGetPhysicalInteractionLength(const G4Track &aTrack, G4double previousStepSize,
                                                                 G4ForceCondition *condition) {
  if (!IsRadiator(aTrack.GetMaterial())) {
    *condition = NotForced;
    return DBL_MAX;
  }
  return G4Cerenkov::PostStepGetPhysicalInteractionLength(aTrack, previousStepSize, condition);
}

G4VParticleChange *RichTbG4Cerenkov::PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) {
  if (!IsRadiator(aTrack.GetMaterial())) {
    aParticleChange.Initialize(aTrack);
    return &aParticleChange;
  }

  G4VParticleChange *change = G4Cerenkov::PostStepDoIt(aTrack, aStep);

  const G4int nPhotons = change->GetNumberOfSecondaries();
  if (nPhotons == 0)
    return change;

  // G4Cerenkov samples (theta, phi) in a frame whose z axis is the step
  // direction p0 and rotates the photon with rotateUz(p0). Rebuild that frame
  // to recover the production angles from the photon direction.
  const G4ThreeVector p0 = aStep.GetDeltaPosition().unit();
  G4ThreeVector ex(1., 0., 0.);
  G4ThreeVector ey(0., 1., 0.);
  ex.rotateUz(p0);
  ey.rotateUz(p0);

  for (G4int i = 0; i < nPhotons; ++i) {
    G4Track *photon = change->GetSecondary(i);
    const G4ThreeVector dir = photon->GetMomentumDirection();
    const G4double cosTheta = dir.dot(p0);
    G4double phi = std::atan2(dir.dot(ey), dir.dot(ex));
    if (phi < 0.)
      phi += twopi;
    const G4double energy = photon->GetKineticEnergy();

    RichTbCkvProdInfoAttach(aTrack, photon, cosTheta, phi, energy);
    RichTbPhotonProductionHisto(aTrack, photon, cosTheta, phi, energy);
  }

  return change;
}
