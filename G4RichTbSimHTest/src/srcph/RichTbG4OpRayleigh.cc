#include "RichTbG4OpRayleigh.hh"

#include "G4SystemOfUnits.hh"
#include "G4Track.hh"
#include "G4ios.hh"
#include "RichTbPhotonUserInfoAttach.hh"

RichTbG4OpRayleigh::RichTbG4OpRayleigh(const G4String &processName) : G4OpRayleigh(processName) {}

G4VParticleChange *RichTbG4OpRayleigh::PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) {
  // Kill photons that are stuck (very many steps), e.g. looping in a radiator.
  const G4int stepNum = aTrack.GetCurrentStepNumber();
  const G4double stepLen = aStep.GetStepLength();

  G4bool kill = false;
  if (stepNum > 1000 && stepLen < 1.e-8 * mm) {
    kill = true;
    G4cout << " Optical Photon killed in Rayleigh after 1000 steps "
           << "current energy step size =  " << aTrack.GetTotalEnergy() << "      " << stepLen << G4endl;
  }
  if (stepNum > 5000) {
    kill = true;
    G4cout << " Optical Photon killed in Rayleigh after 5000 steps" << G4endl;
  }
  if (kill) {
    aParticleChange.Initialize(aTrack);
    aParticleChange.ProposeTrackStatus(fStopAndKill);
    return &aParticleChange;
  }

  // Tag the photon as having Rayleigh scattered, then scatter it.
  RichTbRayleighInfoAttach(aTrack);
  return G4OpRayleigh::PostStepDoIt(aTrack, aStep);
}
