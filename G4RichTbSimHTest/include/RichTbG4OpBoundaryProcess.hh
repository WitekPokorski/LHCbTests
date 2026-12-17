#ifndef RichTbG4OpBoundaryProcess_h
#define RichTbG4OpBoundaryProcess_h 1

#include "G4OpBoundaryProcess.hh"

class G4Material;

// Standard Geant4 optical boundary process with the RichTb additions on top:
//  - photons are killed after a very large number of steps;
//  - photons undergoing total internal reflection inside the crystal radiator
//    are absorbed once they have done more than a few steps;
//  - at the PMT/HPD quartz windows and photocathodes (whose losses are already
//    included in the quantum efficiency) and at the artificial N2 <-> PMT/HPD
//    master volume boundaries, Fresnel reflection is switched off: the photon
//    is always refracted (total internal reflection can still happen).
class RichTbG4OpBoundaryProcess : public G4OpBoundaryProcess {
public:
  explicit RichTbG4OpBoundaryProcess(const G4String &processName = "RichTbG4BoundaryProcess");
  ~RichTbG4OpBoundaryProcess() override = default;

  G4VParticleChange *PostStepDoIt(const G4Track &aTrack, const G4Step &aStep) override;

  // Takes into account the RichTb modifications of the boundary status.
  G4OpBoundaryProcessStatus GetStatus() const override;

  void SetMaxPhotonStepNumber(G4int n) { fMaxPhotStepNum = n; }
  void SetMaxPhotonStepNumberForCrystalTIR(G4int n) { fMaxPhotStepNumCrystalTIR = n; }

private:
  static G4bool IsForcedTransmission(const G4Material *mat1, const G4Material *mat2);

  // Replace the Fresnel reflection proposed by the base class with a Fresnel
  // refraction (same formulae as G4OpBoundaryProcess). Returns false if it
  // could not be done, in which case the base class result is kept.
  G4bool ForceRefraction(const G4Track &aTrack, const G4Step &aStep);

  void KillPhoton();

  G4int fMaxPhotStepNum = 10000;
  G4int fMaxPhotStepNumCrystalTIR = 3;

  G4bool fStatusOverridden = false;
  G4OpBoundaryProcessStatus fRichTbStatus = Undefined;
};

#endif /* RichTbG4OpBoundaryProcess_h */
