#ifndef RichTbG4OpRayleigh_h
#define RichTbG4OpRayleigh_h 1

#include "G4OpRayleigh.hh"

// Standard Geant4 Rayleigh scattering with the RichTb additions on top:
//  - photons stuck in a (near) infinite loop are killed, to save CPU time
//  - every scattering is counted in the photon's RichTbPhotonInfo
class RichTbG4OpRayleigh : public G4OpRayleigh {
public:
  explicit RichTbG4OpRayleigh(const G4String &processName = "RichTbG4OpRayleigh");
  ~RichTbG4OpRayleigh() override = default;

  G4VParticleChange *PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) override;
};

#endif /* RichTbG4OpRayleigh_h */
