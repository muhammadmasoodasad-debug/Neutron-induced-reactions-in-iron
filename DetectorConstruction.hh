// ********************************************************************
// CHANGES:
//   - Removed BPoly absorber volume entirely
//   - Single Iron (G4_Fe) detector volume fills the full 200 cm depth
//   - fAbsorberPV removed; detector accessed via GetDetectorPV()
//   - fGapPV kept as alias to GetDetectorPV() for backward compat
//     with SteppingAction (optional, see note in SteppingAction.hh)
// ********************************************************************

/// \file DetectorConstruction.hh
/// \brief Definition of the B4::DetectorConstruction class

#ifndef B4DetectorConstruction_h
#define B4DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"

class G4VPhysicalVolume;
class G4GlobalMagFieldMessenger;

namespace B4
{

/// Detector construction class.
/// Single Iron (G4_Fe) rectangular detector block.
///   Dimensions : 50 cm x 50 cm x 200 cm (XY x Z)
///   No absorber / no BPoly volume.

class DetectorConstruction : public G4VUserDetectorConstruction
{
  public:
    DetectorConstruction() = default;
    ~DetectorConstruction() override = default;

    G4VPhysicalVolume* Construct() override;
    void ConstructSDandField() override;

    // Primary accessor used by SteppingAction
    const G4VPhysicalVolume* GetDetectorPV() const { return fDetectorPV; }

  private:
    void DefineMaterials();
    G4VPhysicalVolume* DefineVolumes();

    G4VPhysicalVolume* fDetectorPV = nullptr;  // Iron detector physical volume

    G4bool fCheckOverlaps = true;

    static G4ThreadLocal G4GlobalMagFieldMessenger* fMagFieldMessenger;
};

}  // namespace B4

#endif
