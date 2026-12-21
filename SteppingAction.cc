// ********************************************************************
// CHANGES FROM PREVIOUS VERSION:
//   - GetAbsorberPV() / GetGapPV() → GetDetectorPV()
//   - Per-step: calls EventAction::AddStepInDet(edep, zMid, dl)
//   - Per-track: records each unique charged secondary track exactly once
//       → calls EventAction::AddSecondary(ke, theta, phi)
//       → calls EventAction::AddChargedSecondary()
//     Uses fRecordedTracks set (cleared each event via ResetTrackedSet())
//     to guarantee one fill per track regardless of step count.
//   - Primary neutron: PDGCharge = 0 → stepLength = 0, not recorded
//     as secondary (track ID = 1 is excluded).
//   - Angle extraction uses G4ThreeVector::theta() and phi() on the
//     momentum direction of the track at step pre-point.
// ********************************************************************

/// \file SteppingAction.cc
/// \brief Implementation of the B4e::SteppingAction class

#include "SteppingAction.hh"
#include "DetectorConstruction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"

using namespace B4;

namespace B4e
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(const DetectorConstruction* detConstruction,
                               EventAction* eventAction)
  : fDetConstruction(detConstruction), fEventAction(eventAction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  // ── Volume check ─────────────────────────────────────────────────
  auto volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
  if (volume != fDetConstruction->GetDetectorPV()) return;   // outside Iron detector → skip

  // ── Basic step quantities ─────────────────────────────────────────
  auto   track   = step->GetTrack();
  G4double edep  = step->GetTotalEnergyDeposit();

  // Track length: only for charged particles
  // Primary neutron (PDGCharge = 0) → stepLength = 0
  G4double stepLength = 0.;
  if (track->GetDefinition()->GetPDGCharge() != 0.) {
    stepLength = step->GetStepLength();
  }

  // Z midpoint in global frame (G4 internal units)
  G4double zMid = 0.5 * (step->GetPreStepPoint() ->GetPosition().z()
                        + step->GetPostStepPoint()->GetPosition().z());

  // ── Fill step-level histograms ────────────────────────────────────
  fEventAction->AddStepInDet(edep, zMid, stepLength);

  // ── Secondary / angle tracking (once per unique charged track) ────
  G4int trackID = track->GetTrackID();

  // Primary neutron is always trackID = 1 and the FIRST track in every event.
  // Use its appearance to flush the recorded-tracks set for the new event.
  if (trackID == 1) {
    fRecordedTracks.clear();   // reset at event boundary
    return;                    // primary neutron itself never recorded as secondary
  }
  if (track->GetDefinition()->GetPDGCharge() == 0.) return;  // neutral secondaries
  if (fRecordedTracks.count(trackID)) return;                // already recorded

  // First step of this charged secondary inside the detector
  fRecordedTracks.insert(trackID);

  // Kinetic energy at the pre-step point (= at creation for the first step)
  G4double ke = step->GetPreStepPoint()->GetKineticEnergy();

  // Momentum direction at pre-step → angles
  G4ThreeVector dir = step->GetPreStepPoint()->GetMomentumDirection();
  G4double theta    = dir.theta();   // polar angle [0, pi]   radians
  G4double phi      = dir.phi();     // azimuthal   [-pi,+pi] radians

  fEventAction->AddSecondary(ke, theta, phi);
  fEventAction->AddChargedSecondary();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B4e
