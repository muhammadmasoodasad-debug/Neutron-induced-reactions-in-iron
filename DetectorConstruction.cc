// ********************************************************************
// CHANGES FROM PREVIOUS VERSION:
//   - Removed BoratedPolyethylene material definition entirely
//   - Removed Iron target slab (5 cm); entire detector is now Iron
//   - Single G4_Fe volume: 50 cm x 50 cm x 200 cm
//   - fAbsorberPV removed; single fDetectorPV used
//   - World dimensions updated accordingly
//   - Visualisation: single blue Iron detector block
// ********************************************************************

/// \file DetectorConstruction.cc
/// \brief Implementation of the B4::DetectorConstruction class

#include "DetectorConstruction.hh"

#include "G4AutoDelete.hh"
#include "G4Box.hh"
#include "G4Colour.hh"
#include "G4GlobalMagFieldMessenger.hh"
#include "G4LogicalVolume.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"

namespace B4
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4ThreadLocal G4GlobalMagFieldMessenger* DetectorConstruction::fMagFieldMessenger = nullptr;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  DefineMaterials();
  return DefineVolumes();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::DefineMaterials()
{
  auto nistManager = G4NistManager::Instance();

  // Iron detector material — full NIST definition (rho = 7.874 g/cm3)
  nistManager->FindOrBuildMaterial("G4_Fe");

  // Vacuum world
  new G4Material("Galactic", /*z=*/1., /*a=*/1.01 * g / mole,
                 universe_mean_density, kStateGas, 2.73 * kelvin, 3.e-18 * pascal);

  G4cout << *(G4Material::GetMaterialTable()) << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::DefineVolumes()
{
  // ── Detector dimensions ──────────────────────────────────────────
  // Single Iron block: same total size as previous two-volume assembly
  G4double detSizeXY = 50.  * cm;   // transverse cross-section
  G4double detSizeZ  = 200. * cm;   // full longitudinal depth (range study)

  // World: 10 % clearance on all sides
  G4double worldSizeXY = 1.1 * detSizeXY;
  G4double worldSizeZ  = 1.1 * detSizeZ;

  // ── Materials ────────────────────────────────────────────────────
  auto worldMat = G4Material::GetMaterial("Galactic");
  auto ironMat  = G4Material::GetMaterial("G4_Fe");

  if (!worldMat || !ironMat) {
    G4ExceptionDescription msg;
    msg << "Cannot retrieve materials already defined.";
    G4Exception("DetectorConstruction::DefineVolumes()",
                "MyCode0001", FatalException, msg);
  }

  // ── World volume ─────────────────────────────────────────────────
  auto worldS  = new G4Box("World", worldSizeXY / 2, worldSizeXY / 2, worldSizeZ / 2);
  auto worldLV = new G4LogicalVolume(worldS, worldMat, "World");
  auto worldPV = new G4PVPlacement(nullptr, G4ThreeVector(),
                                   worldLV, "World", nullptr,
                                   false, 0, fCheckOverlaps);

  // ── Iron detector (centred in world) ─────────────────────────────
  auto detS  = new G4Box("IronDetector", detSizeXY / 2, detSizeXY / 2, detSizeZ / 2);
  auto detLV = new G4LogicalVolume(detS, ironMat, "IronDetector");
  fDetectorPV = new G4PVPlacement(nullptr,
                                  G4ThreeVector(0., 0., 0.),
                                  detLV, "IronDetector", worldLV,
                                  false, 0, fCheckOverlaps);

  // ── Print geometry summary ────────────────────────────────────────
  G4cout << G4endl
         << "------------------------------------------------------------" << G4endl
         << "---> Neutron Iron Detector geometry:" << G4endl
         << "     Material          : G4_Fe (Iron, rho = 7.874 g/cm3)" << G4endl
         << "     Longitudinal depth: " << detSizeZ  / cm << " cm" << G4endl
         << "     Cross-section (XY): " << detSizeXY / cm << " cm x "
                                        << detSizeXY / cm << " cm" << G4endl
         << "------------------------------------------------------------" << G4endl;

  // ── Visualisation ────────────────────────────────────────────────
  worldLV->SetVisAttributes(G4VisAttributes::GetInvisible());

  auto detVis = new G4VisAttributes(G4Colour(0.25, 0.55, 0.90));  // steel-blue
  detVis->SetVisibility(true);
  detLV->SetVisAttributes(detVis);

  return worldPV;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void DetectorConstruction::ConstructSDandField()
{
  G4ThreeVector fieldValue;   // zero field
  fMagFieldMessenger = new G4GlobalMagFieldMessenger(fieldValue);
  fMagFieldMessenger->SetVerboseLevel(1);
  G4AutoDelete::Register(fMagFieldMessenger);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B4
