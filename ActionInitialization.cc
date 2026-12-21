// ********************************************************************
// CHANGES: None — ActionInitialization unchanged.
// SteppingAction::ResetTrackedSet() is called from SteppingAction itself
// at the start of each event by checking track ID == 1 as the sentinel
// (the primary neutron is always track 1 and always the first track seen
//  in a new event), so no extra hook is needed here.
//
// Alternative: expose SteppingAction* and call Reset from EventAction —
// not needed for this simulation.
// ********************************************************************

/// \file ActionInitialization.cc
/// \brief Implementation of the B4e::ActionInitialization class

#include "ActionInitialization.hh"
#include "EventAction.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "SteppingAction.hh"

using namespace B4;

namespace B4e
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

ActionInitialization::ActionInitialization(DetectorConstruction* detConstruction)
  : fDetConstruction(detConstruction)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void ActionInitialization::BuildForMaster() const
{
  SetUserAction(new RunAction);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void ActionInitialization::Build() const
{
  SetUserAction(new PrimaryGeneratorAction);
  SetUserAction(new RunAction);
  auto eventAction = new EventAction;
  SetUserAction(eventAction);
  SetUserAction(new SteppingAction(fDetConstruction, eventAction));
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B4e
