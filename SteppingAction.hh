// ********************************************************************
// CHANGES:
//   - GetAbsorberPV() / GetGapPV() replaced with GetDetectorPV()
//   - Secondary particle angle + KE extraction added
//   - Secondary tracking uses fSecondaryTracked set to avoid
//     double-counting the same track across multiple steps
// ********************************************************************

/// \file SteppingAction.hh
/// \brief Definition of the B4e::SteppingAction class

#ifndef B4eSteppingAction_h
#define B4eSteppingAction_h 1

#include "G4UserSteppingAction.hh"
#include "globals.hh"
#include <set>

namespace B4
{
class DetectorConstruction;
}

namespace B4e
{

class EventAction;

class SteppingAction : public G4UserSteppingAction
{
  public:
    SteppingAction(const B4::DetectorConstruction* detConstruction,
                   EventAction* eventAction);
    ~SteppingAction() override = default;

    void UserSteppingAction(const G4Step* step) override;

  private:
    const B4::DetectorConstruction* fDetConstruction = nullptr;
    EventAction*                    fEventAction      = nullptr;

    // Track IDs already recorded as secondaries this event
    // (avoids filling angle/KE histogram once per step instead of once per track)
    std::set<G4int> fRecordedTracks;

  public:
    // Called by EventAction::BeginOfEventAction to reset the set
    void ResetTrackedSet() { fRecordedTracks.clear(); }
};

}  // namespace B4e

#endif
