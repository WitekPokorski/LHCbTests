# G4RichTbSimHTest

Standalone Geant4 simulation of the LHCb RICH upgrade test beam (crystal
radiator read out by MaPMTs), originally part of the LHCb Geant4 test suite.

## Requirements

- Geant4 11.x (tested with 11.5)
- ROOT (Hist, Tree)
- CMake >= 3.16

## Build

```bash
mkdir build && cd build
cmake .. -DGeant4_DIR=<geant4-install>/lib64/cmake/Geant4 \
         -DROOT_DIR=<root-install>/cmake \
         -DCMAKE_INSTALL_PREFIX=../Install
make -j && make install
```

## Run

```bash
source <geant4-install>/bin/geant4.sh
export LD_LIBRARY_PATH=<root-install>/lib:$LD_LIBRARY_PATH
export PATH=<path-to>/Install/bin:$PATH
G4RichTbSimHTest.py        # output in ./G4RichTbSimHTestOutput/
```

The run configuration is read from `options/RunConfig.dat` (format described in
`options/RunConfigDoc.txt`); by default 1000 events of 100 GeV pi- in batch mode.
Output: `RichTbSim_MC_Histograms.root` and `RichTbSim_MC.file`.

The data directory (containing `options/` and `InputData/`) is looked up in
this order:

1. `$G4RICHTBSIMH_DATA`
2. `$GEANT4_PROJECT_ROOT/InstallArea/$BINARY_TAG/data` (LHCb layout)
3. `<CMAKE_INSTALL_PREFIX>/data` (compiled in)

## Optical physics

The optical processes are the standard Geant4 ones, with the RichTb-specific
behaviour added in subclasses (`src/srcph/RichTbG4*.cc`):

- `RichTbG4Cerenkov` (`G4Cerenkov`): photons are produced only in radiator
  materials (those defining the `CKVRNDX` property: crystal, N2, C4F10), and
  each photon is tagged with its production angles and energy.
- `RichTbG4OpRayleigh` (`G4OpRayleigh`): kills looping photons and counts
  Rayleigh scatterings per photon.
- `RichTbG4OpBoundaryProcess` (`G4OpBoundaryProcess`): kills photons after
  10000 steps, absorbs photons trapped by total internal reflection in the
  crystal, and disables Fresnel reflection at the PMT/HPD windows and
  photocathodes (already included in the quantum efficiency) and at artificial
  volume boundaries.
- Bulk absorption uses the stock `G4OpAbsorption`.
