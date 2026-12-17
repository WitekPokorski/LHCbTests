cmake_minimum_required(VERSION 3.16...3.31)
project(G4RichTbSimHTest LANGUAGES CXX)

#----------------------------------------------------------------------------
# Geant4 (e.g. -DGeant4_DIR=/home/witoldp/GEANT4/Install/lib64/cmake/Geant4)
option(WITH_GEANT4_UIVIS "Build with Geant4 UI and Vis drivers" ON)
if(WITH_GEANT4_UIVIS)
  find_package(Geant4 REQUIRED ui_all vis_all)
else()
  find_package(Geant4 REQUIRED)
endif()
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# ROOT (e.g. -DROOT_DIR=/home/witoldp/root_install/cmake)
find_package(ROOT REQUIRED COMPONENTS Hist Tree)

add_executable(G4RichTbSimHTest
    src/srcev/RichTbAnalysisManager.cc
    src/srcev/RichTbCounter.cc
    src/srcev/RichTbEventAction.cc
    src/srcev/RichTbPEInfo.cc
    src/srcev/RichTbPeUserInfoAttach.cc
    src/srcev/RichTbPhotonInfo.cc
    src/srcev/RichTbPhotonProdHisto.cc
    src/srcev/RichTbPhotonUserInfoAttach.cc
    src/srcev/RichTbPmtSteppingAction.cc
    src/srcev/RichTbStackingAction.cc
    src/srcev/RichTbSteppingAction.cc
    src/srcev/RichTbSteppingActionBase.cc
    src/srcev/RichTbTrackingAction.cc
    src/srcev/RichTbUserTrackInfo.cc
    src/srcgr/RichTbGraphics.cc
    src/srcgr/RichTbVisManager.cc
    src/srcgy/RichTbGeometryParameters.cc
    src/srcgy/RichTbHall.cc
    src/srcgy/RichTbHpd.cc
    src/srcgy/RichTbMaterial.cc
    src/srcgy/RichTbMaterialParameters.cc
    src/srcgy/RichTbPMT.cc
    src/srcgy/RichTbROGeometry.cc
    src/srcgy/RichTbROGeometryHpd.cc
    src/srcgy/RichTbSurface.cc
    src/srcgy/RichTbSurfaceDefinition.cc
    src/srcgy/RichTbUpgradeCrystal.cc
    src/srcgy/RichTbUpgradeCrystalCover.cc
    src/srcgy/RichTbUpgradeCrystalMaster.cc
    src/srcgy/RichTbUpgradeDarkCover.cc
    src/srcgy/RichTbUpgradeDetectorConstruction.cc
    src/srcgy/RichTbUpgradeEC.cc
    src/srcgy/RichTbUpgradeLens.cc
    src/srcgy/RichTbUpgradeMaster.cc
    src/srcgy/RichTbUpgradeMirror.cc
    src/srcgy/RichTbUpgradePhDFrame.cc
    src/srcgy/RichTbUpgradePhDetSupFrame.cc
    src/srcgy/RichTbUpgradeRadiator.cc
    src/srcgy/RichTbUpgradeVessel.cc
    src/srcmain/RichTbSim.cc
    src/srcmn/RichTbBeamProperty.cc
    src/srcmn/RichTbHit.cc
    src/srcmn/RichTbIOData.cc
    src/srcmn/RichTbPmtPixelEfficiency.cc
    src/srcmn/RichTbRunAction.cc
    src/srcmn/RichTbRunConfig.cc
    src/srcmn/RichTbUpgradeHpdSD.cc
    src/srcmn/RichTbUpgradeSD.cc
    src/srcph/HpdSiEnergyLoss.cc
    src/srcph/PixelHpdPhotoElectricEffect.cc
    src/srcph/PmtAnodeEnergyLoss.cc
    src/srcph/PmtPhotoElectricEffect.cc
    src/srcph/RichTbG4Cerenkov.cc
    src/srcph/RichTbG4OpBoundaryProcess.cc
    src/srcph/RichTbG4OpRayleigh.cc
    src/srcph/RichTbPhotoElectron.cc
    src/srcph/RichTbPhysicsList.cc
    src/srcph/RichTbPrimaryGeneratorAction.cc
)
target_include_directories(G4RichTbSimHTest
    PRIVATE
        include
)
# Default location of options/ and InputData/ (overridable at run time
# with the G4RICHTBSIMH_DATA environment variable).
target_compile_definitions(G4RichTbSimHTest
    PRIVATE
        RICHTBSIMH_DEFAULT_DATA_DIR="${CMAKE_INSTALL_PREFIX}/data"
)
target_link_libraries(G4RichTbSimHTest
    PRIVATE
        ${Geant4_LIBRARIES}
        ROOT::Hist
        ROOT::Tree
)
install(TARGETS G4RichTbSimHTest)
install(
    PROGRAMS
        scripts/G4RichTbSimHTest.py
    TYPE BIN
)
install(
    DIRECTORY
        options
        InputData
    DESTINATION
        data
)
