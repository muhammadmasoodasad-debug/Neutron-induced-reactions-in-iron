// ********************************************************************
// CHANGES:
//   - Removed BPoly (Gap) accumulators; single Iron detector only
//   - Added per-event accumulators:
//       fRangeInDet     : total charged track length in Iron detector
//   - Added per-step fill methods called by SteppingAction:
//       AddStepInDet(edep, z, dl, theta, phi)
//           fills H1(4) BraggCurve, H1(5) theta, H1(6) phi
//   - AddAbs() removed; replaced by AddEnergy() / AddTrackL()
//
// Histogram index map (defined in RunAction):
//   H1(0)  Etarget      — Edep in Iron detector per event        (MeV)
//   H1(1)  Ldet         — charged track length per event         (cm)
//   H1(2)  SecKE        — kinetic energy of charged secondaries  (MeV)
//   H1(3)  SecMult      — charged secondary multiplicity/event
//   H1(4)  BraggCurve   — dE vs depth in detector               (MeV vs cm)
//   H1(5)  Theta        — polar angle of charged secondaries     (deg)
//   H1(6)  Phi          — azimuthal angle of charged secondaries (deg)
//   H1(7)  Range        — per-event total charged range          (cm)
//   H1(8)  EnergyLossVsZ— dE vs Z step-wise (same as Bragg,
//                          finer 1 mm bins for dE/dx profile)
// ********************************************************************

/// \file EventAction.hh
/// \brief Definition of the B4e::EventAction class

#ifndef B4eEventAction_h
#define B4eEventAction_h 1

#include "G4UserEventAction.hh"
#include "globals.hh"

namespace B4e
{

class EventAction : public G4UserEventAction
{
  public:
    EventAction()           = default;
    ~EventAction() override = default;

    void BeginOfEventAction(const G4Event* event) override;
    void EndOfEventAction  (const G4Event* event) override;

    // Called by SteppingAction every step inside Iron detector
    // edep  : energy deposited in this step (G4 internal units)
    // z     : global Z midpoint of step     (G4 internal units)
    // dl    : step length (charged only, else 0)
    void AddStepInDet(G4double edep, G4double z, G4double dl);

    // Called by SteppingAction when a new secondary is created inside detector
    // ke    : kinetic energy of secondary (G4 internal units)
    // theta : polar angle of secondary momentum (radians)
    // phi   : azimuthal angle of secondary momentum (radians)
    void AddSecondary(G4double ke, G4double theta, G4double phi);

    // Accumulate charged multiplicity per event
    void AddChargedSecondary() { ++fChargedSecMult; }

  private:
    // Per-event accumulators
    G4double fEnergyDet     = 0.;  // total Edep in Iron detector (G4 units)
    G4double fTrackLDet     = 0.;  // total charged track length  (G4 units)
    G4double fRangeInDet    = 0.;  // synonym for fTrackLDet (kept separate for H1(7))
    G4int    fChargedSecMult = 0;  // charged secondary count per event
};

}  // namespace B4e

#endif
