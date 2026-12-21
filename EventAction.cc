// ********************************************************************
// CHANGES FROM PREVIOUS VERSION:
//   - Removed BPoly (fEnergyGap / fTrackLGap) accumulators
//   - Single Iron detector: fEnergyDet / fTrackLDet / fRangeInDet
//   - AddStepInDet(): fills BraggCurve H1(4) and EnergyLossVsZ H1(8)
//   - AddSecondary(): fills SecKE H1(2), Theta H1(5), Phi H1(6)
//   - AddChargedSecondary(): increments fChargedSecMult
//   - EndOfEventAction: fills H1(0,1,3,7) and ntuple cols 0-3
//   - BeginOfEventAction: calls SteppingAction::ResetTrackedSet()
//     via RunManager (see note below — alternative: reset in SteppingAction)
// ********************************************************************

/// \file EventAction.cc
/// \brief Implementation of the B4e::EventAction class

#include "EventAction.hh"

#include "G4AnalysisManager.hh"
#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

#include <iomanip>

namespace B4e
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event* /*event*/)
{
  fEnergyDet      = 0.;
  fTrackLDet      = 0.;
  fRangeInDet     = 0.;
  fChargedSecMult = 0;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Per-step fill: called by SteppingAction for every step inside IronDetector
// edep : energy deposited this step (G4 internal units → converted to MeV)
// z    : global Z midpoint of step (G4 internal units)
// dl   : step length if charged particle, else 0
void EventAction::AddStepInDet(G4double edep, G4double z, G4double dl)
{
  // Accumulate event totals
  fEnergyDet  += edep;
  fTrackLDet  += dl;
  fRangeInDet += dl;   // same accumulator — filled separately in ntuple as "Range"

  if (edep <= 0.) return;

  auto am = G4AnalysisManager::Instance();

  // H1(4) BraggCurve: depth from detector front face
  // Detector front face is at z = -detSizeZ/2 = -100 cm (world centre = 0)
  G4double depthCm = (z + 100. * cm) / cm;   // convert to cm, 0 at entrance
  if (depthCm >= 0.) {
    am->FillH1(4, depthCm, edep / MeV);
  }

  // H1(8) EnergyLossVsZ: finer 1 mm binning over first 200 mm (20 cm)
  G4double depthMm = depthCm * 10.;           // cm → mm
  if (depthMm >= 0. && depthMm <= 200.) {
    am->FillH1(8, depthMm, edep / MeV);
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Per-secondary fill: called by SteppingAction once per unique charged track
// ke    : kinetic energy at track creation (G4 internal units)
// theta : polar angle of momentum direction (radians, 0 = forward)
// phi   : azimuthal angle (radians, -pi to +pi)
void EventAction::AddSecondary(G4double ke, G4double theta, G4double phi)
{
  auto am = G4AnalysisManager::Instance();

  // H1(2) SecKE
  am->FillH1(2, ke / MeV);

  // H1(5) Theta in degrees
  am->FillH1(5, theta / CLHEP::deg);

  // H1(6) Phi in degrees
  am->FillH1(6, phi / CLHEP::deg);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::EndOfEventAction(const G4Event* event)
{
  auto am = G4AnalysisManager::Instance();

  // H1(0): total Edep per event
  am->FillH1(0, fEnergyDet / MeV);

  // H1(1): total charged track length per event
  am->FillH1(1, fTrackLDet / cm);

  // H1(3): charged secondary multiplicity per event
  am->FillH1(3, static_cast<G4double>(fChargedSecMult));

  // H1(7): per-event total charged range
  am->FillH1(7, fRangeInDet / cm);

  // Ntuple (one row per event)
  am->FillNtupleDColumn(0, fEnergyDet  / MeV);
  am->FillNtupleDColumn(1, fTrackLDet  / cm);
  am->FillNtupleIColumn(2, fChargedSecMult);
  am->FillNtupleDColumn(3, fRangeInDet / cm);
  am->AddNtupleRow();

  // Per-event console print
  auto eventID     = event->GetEventID();
  auto printModulo = G4RunManager::GetRunManager()->GetPrintProgress();
  if ((printModulo > 0) && (eventID % printModulo == 0)) {
    G4cout << "   IronDetector : Edep = "
           << std::setw(7) << G4BestUnit(fEnergyDet, "Energy")
           << "   charged track length = "
           << std::setw(7) << G4BestUnit(fTrackLDet, "Length")
           << "   secondaries = " << fChargedSecMult << G4endl;
    G4cout << "--> End of event " << eventID << "\n" << G4endl;
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B4e
