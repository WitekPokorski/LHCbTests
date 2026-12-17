#ifndef RichTbG4Cerenkov_h
#define RichTbG4Cerenkov_h 1

#include "G4Cerenkov.hh"

#include <vector>

// Standard Geant4 Cerenkov process with the RichTb additions on top:
//  - Cerenkov photons are only produced in the RichTb radiators, i.e. in the
//    materials that define the "CKVRNDX" property (crystal, N2, C4F10 gas).
//    Other materials with a RINDEX (quartz windows, vacuum, ...) are only
//    used for photon propagation and do not radiate.
//  - every Cerenkov photon gets a RichTbPhotonInfo attached that records its
//    production angles (theta, phi w.r.t. the parent direction), its energy
//    and the parent track momentum.
class RichTbG4Cerenkov : public G4Cerenkov {
public:
  explicit RichTbG4Cerenkov(const G4String &processName = "RichTbCerenkov");
  ~RichTbG4Cerenkov() override = default;

  void BuildPhysicsTable(const G4ParticleDefinition &aParticleType) override;

  G4double PostStepGetPhysicalInteractionLength(const G4Track &aTrack, G4double previousStepSize,
                                                G4ForceCondition *condition) override;

  G4VParticleChange *PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) override;

private:
  G4bool IsRadiator(const G4Material *aMaterial) const;

  // Indexed by G4Material index: does the material define CKVRNDX?
  std::vector<G4bool> fIsRadiator;
};

#endif /* RichTbG4Cerenkov_h */
