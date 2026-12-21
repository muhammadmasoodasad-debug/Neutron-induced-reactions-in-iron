// ********************************************************************
// CHANGES FROM PREVIOUS VERSION:
//   - Removed BPoly-related histograms (EnergyLossVsZ H1(4-old),
//     BraggCurve H1(5-old), Range H1(6-old))
//   - Removed Etarget / Ltarget (two-volume split) — single detector now
//   - Complete new histogram set for single Iron detector:
//
//   H1(0)  Etotal       — total Edep in Iron detector per event  [MeV,  110 bins, 0–110 MeV]
//   H1(1)  Ldet         — total charged track length per event   [cm,   200 bins, 0–250 cm]
//   H1(2)  SecKE        — KE of each charged secondary at birth  [MeV,  200 bins, 0–100 MeV]
//   H1(3)  SecMult      — charged secondary multiplicity/event   [int,   20 bins, 0–20]
//   H1(4)  BraggCurve   — dE(MeV) vs depth(cm) in detector      [cm,   500 bins, 0–200 cm]
//   H1(5)  Theta        — polar angle of charged secondaries     [deg,  180 bins, 0–180 deg]
//   H1(6)  Phi          — azimuthal angle of charged secondaries [deg,  360 bins, -180–180 deg]
//   H1(7)  Range        — per-event total charged range          [cm,   200 bins, 0–250 cm]
//   H1(8)  EnergyLossVsZ— step dE(MeV) vs depth(mm) fine-binned [mm,   200 bins, 0–200 mm]
//                         (0–200 mm = 0–20 cm, best for dE/dx near entrance)
//
//   Ntuple columns (one row per event):
//     col 0  Etotal     — total Edep (MeV)
//     col 1  Ldet       — total charged track length (cm)
//     col 2  SecMult    — charged secondary count
//     col 3  Range      — total charged range (cm, same as Ldet per event)
// ********************************************************************

/// \file RunAction.cc
/// \brief Implementation of the B4::RunAction class

#include "RunAction.hh"

#include "G4AnalysisManager.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "globals.hh"

namespace B4
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

RunAction::RunAction()
{
  G4RunManager::GetRunManager()->SetPrintProgress(1);

  auto am = G4AnalysisManager::Instance();
  am->SetVerboseLevel(1);
  am->SetNtupleMerging(true);

  // ────────────────────────────────────────────────────────────────
  // H1(0): Total energy deposition in Iron detector per event
  //   110 bins, 0 – 110 MeV  (beam = 100 MeV neutron)
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("Etotal",
               "Total Edep in Iron Detector;Energy Deposit (MeV);Counts",
               110, 0., 110. * MeV);

  // ────────────────────────────────────────────────────────────────
  // H1(1): Total charged secondary track length per event
  //   200 bins, 0 – 250 cm
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("Ldet",
               "Charged Track Length in Iron Detector;Track Length (cm);Counts",
               200, 0., 250. * cm);

  // ────────────────────────────────────────────────────────────────
  // H1(2): Kinetic energy of each charged secondary at creation
  //   200 bins, 0 – 100 MeV
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("SecKE",
               "Kinetic Energy of Charged Secondaries;KE (MeV);Counts",
               200, 0., 100. * MeV);

  // ────────────────────────────────────────────────────────────────
  // H1(3): Charged secondary multiplicity per event
  //   20 bins, 0 – 20
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("SecMult",
               "Charged Secondary Multiplicity per Event;Multiplicity;Counts",
               20, 0., 20.);

  // ────────────────────────────────────────────────────────────────
  // H1(4): Bragg-like energy deposition curve (dE vs depth)
  //   500 bins over 200 cm  → 4 mm/bin
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("BraggCurve",
               "Bragg Curve in Iron Detector;Depth (cm);dE (MeV)",
               500, 0., 200. * cm);

  // ────────────────────────────────────────────────────────────────
  // H1(5): Polar angle (theta) of charged secondaries
  //   180 bins, 0 – 180 degrees
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("Theta",
               "Polar Angle of Charged Secondaries;#theta (deg);Counts",
               180, 0., 180.);

  // ────────────────────────────────────────────────────────────────
  // H1(6): Azimuthal angle (phi) of charged secondaries
  //   360 bins, -180 – +180 degrees
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("Phi",
               "Azimuthal Angle of Charged Secondaries;#phi (deg);Counts",
               360, -180., 180.);

  // ────────────────────────────────────────────────────────────────
  // H1(7): Per-event total range of charged secondaries
  //   200 bins, 0 – 250 cm
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("Range",
               "Range of Charged Secondaries in Iron Detector;Range (cm);Counts",
               200, 0., 250. * cm);

  // ────────────────────────────────────────────────────────────────
  // H1(8): Fine-resolution dE/dx profile near detector entrance
  //   200 bins, 0 – 200 mm (= 0 – 20 cm), bin width = 1 mm
  //   Useful for resolving early Bragg structure / dE/dx shape
  // ────────────────────────────────────────────────────────────────
  am->CreateH1("EnergyLossVsZ",
               "Energy Loss Profile in Iron Detector;Depth (mm);dE (MeV)",
               200, 0., 200. * mm);

  // ────────────────────────────────────────────────────────────────
  // Ntuple: one row per event — scalar event-level quantities
  // ────────────────────────────────────────────────────────────────
  am->CreateNtuple("B4", "Iron Detector - Neutron Simulation");
  am->CreateNtupleDColumn("Etotal");    // col 0 — total Edep (MeV)
  am->CreateNtupleDColumn("Ldet");      // col 1 — total charged track length (cm)
  am->CreateNtupleIColumn("SecMult");   // col 2 — charged secondary count (integer)
  am->CreateNtupleDColumn("Range");     // col 3 — total charged range (cm)
  am->FinishNtuple();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::BeginOfRunAction(const G4Run* /*run*/)
{
  auto am = G4AnalysisManager::Instance();
  am->OpenFile("B4neutron_iron.root");
  G4cout << "Using " << am->GetType() << G4endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void RunAction::EndOfRunAction(const G4Run* /*run*/)
{
  auto am = G4AnalysisManager::Instance();

  if (am->GetH1(0)) {
    G4cout << G4endl << " ----> Histogram statistics ";
    if (isMaster) G4cout << "(full run)" << G4endl << G4endl;
    else          G4cout << "(local thread)" << G4endl << G4endl;

    G4cout << " Etotal  : mean = "
           << G4BestUnit(am->GetH1(0)->mean(), "Energy")
           << "  rms = "
           << G4BestUnit(am->GetH1(0)->rms(),  "Energy") << G4endl;

    G4cout << " Ldet    : mean = "
           << G4BestUnit(am->GetH1(1)->mean(), "Length")
           << "  rms = "
           << G4BestUnit(am->GetH1(1)->rms(),  "Length") << G4endl;

    G4cout << " SecKE   : mean = "
           << G4BestUnit(am->GetH1(2)->mean(), "Energy")
           << "  rms = "
           << G4BestUnit(am->GetH1(2)->rms(),  "Energy") << G4endl;

    G4cout << " SecMult : mean = " << am->GetH1(3)->mean()
           << "  rms = "           << am->GetH1(3)->rms() << G4endl;

    G4cout << " Theta   : mean = " << am->GetH1(5)->mean()
           << " deg  rms = "       << am->GetH1(5)->rms() << " deg" << G4endl;

    G4cout << " Phi     : mean = " << am->GetH1(6)->mean()
           << " deg  rms = "       << am->GetH1(6)->rms() << " deg" << G4endl;

    G4cout << " Range   : mean = "
           << G4BestUnit(am->GetH1(7)->mean(), "Length")
           << "  rms = "
           << G4BestUnit(am->GetH1(7)->rms(),  "Length") << G4endl;
  }

  am->Write();
  am->CloseFile();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B4
