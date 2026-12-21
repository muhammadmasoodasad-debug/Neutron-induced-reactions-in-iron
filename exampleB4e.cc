// ********************************************************************
// CHANGES FROM ORIGINAL:
//   - Added three physics list options for neutron simulation:
//       (1) QGSP_BIC_HP   -- recommended for neutrons at all energies
//       (2) FTFP_BERT_HP  -- Fritiof/Bertini + high-precision neutron data
//       (3) Shielding     -- purpose-built for neutron shielding studies
//     Only ONE is active at a time; the other two are commented out.
//     Currently ACTIVE: QGSP_BIC_HP
//   - Removed FTFP_BERT (original) physics list include
// ********************************************************************

/// \file exampleB4e.cc
/// \brief Main program of the B4/B4e example (neutron simulation)

#include "ActionInitialization.hh"
#include "DetectorConstruction.hh"

// ---- Physics List Options (uncomment ONE, comment the other two) ----
//#include "QGSP_BIC_HP.hh"       // ACTIVE: Binary cascade + High-Precision neutron (recommended)
#include "FTFP_BERT_HP.hh"   // Option 2: Fritiof/Bertini + High-Precision neutron data
// #include "Shielding.hh"       // Option 3: Purpose-built for neutron shielding, full energy range
// --------------------------------------------------------------------

#include "G4RunManagerFactory.hh"
#include "G4SteppingVerbose.hh"
#include "G4UIExecutive.hh"
#include "G4UIcommand.hh"
#include "G4UImanager.hh"
#include "G4VisExecutive.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

namespace
{
void PrintUsage()
{
  G4cerr << " Usage: " << G4endl;
  G4cerr << " exampleB4e [-m macro ] [-u UIsession] [-t nThreads] [-vDefault]" << G4endl;
  G4cerr << "   note: -t option is available only for multi-threaded mode." << G4endl;
}
}  // namespace

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

int main(int argc, char** argv)
{
  if (argc > 7) {
    PrintUsage();
    return 1;
  }

  G4String macro;
  G4String session;
  G4bool verboseBestUnits = true;
#ifdef G4MULTITHREADED
  G4int nThreads = 0;
#endif

  for (G4int i = 1; i < argc; i = i + 2) {
    if (G4String(argv[i]) == "-m")
      macro = argv[i + 1];
    else if (G4String(argv[i]) == "-u")
      session = argv[i + 1];
#ifdef G4MULTITHREADED
    else if (G4String(argv[i]) == "-t") {
      nThreads = G4UIcommand::ConvertToInt(argv[i + 1]);
    }
#endif
    else if (G4String(argv[i]) == "-vDefault") {
      verboseBestUnits = false;
      --i;
    }
    else {
      PrintUsage();
      return 1;
    }
  }

  G4UIExecutive* ui = nullptr;
  if (!macro.size()) {
    ui = new G4UIExecutive(argc, argv, session);
  }

  if (verboseBestUnits) {
    G4int precision = 4;
    G4SteppingVerbose::UseBestUnit(precision);
  }

  auto runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);
#ifdef G4MULTITHREADED
  if (nThreads > 0) {
    runManager->SetNumberOfThreads(nThreads);
  }
#endif

  // Set mandatory initialization classes
  auto detConstruction = new B4::DetectorConstruction();
  runManager->SetUserInitialization(detConstruction);

  // ---- Physics List (only ONE active at a time) ----
  //auto physicsList = new QGSP_BIC_HP;       // ACTIVE
  auto physicsList = new FTFP_BERT_HP;   // Option 2 — uncomment to use
  // auto physicsList = new Shielding;       // Option 3 — uncomment to use
  runManager->SetUserInitialization(physicsList);

  auto actionInitialization = new B4e::ActionInitialization(detConstruction);
  runManager->SetUserInitialization(actionInitialization);

  // Initialize visualization
  auto visManager = new G4VisExecutive;
  visManager->Initialize();

  auto UImanager = G4UImanager::GetUIpointer();

  if (macro.size()) {
    G4String command = "/control/execute ";
    UImanager->ApplyCommand(command + macro);
  }
  else {
    UImanager->ApplyCommand("/control/execute init_vis.mac");
    if (ui->IsGUI()) {
      UImanager->ApplyCommand("/control/execute gui.mac");
    }
    ui->SessionStart();
    delete ui;
  }

  delete visManager;
  delete runManager;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
