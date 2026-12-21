/// \file ActionInitialization.hh
/// \brief Definition of the B4e::ActionInitialization class
// (No changes from previous version — included for completeness)

#ifndef B4eActionInitialization_h
#define B4eActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

namespace B4
{
class DetectorConstruction;
}

namespace B4e
{

class ActionInitialization : public G4VUserActionInitialization
{
  public:
    ActionInitialization(B4::DetectorConstruction* detConstruction);
    ~ActionInitialization() override = default;

    void BuildForMaster() const override;
    void Build() const override;

  private:
    B4::DetectorConstruction* fDetConstruction = nullptr;
};

}  // namespace B4e

#endif
