// ROOT macro file for plotting example B4 ntuple
//
// Can be run from ROOT session:
// root[0] .x plotNtuple.C

{
  gROOT->Reset();
  gROOT->SetStyle("Plain");

  // Draw histos filled by Geant4 simulation
  //

  // Open file filled by Geant4 simulation
  TFile f("B4neutron.root");

  // Create a canvas and divide it into 2x2 pads
  TCanvas* c1 = new TCanvas("c1", "", 20, 20, 1000, 1000);
  c1->Divide(2,2);

  // Get ntuple
  TNtuple* ntuple = (TNtuple*)f.Get("B4");

  // Draw Etarget histogram in the pad 1
  c1->cd(1);
  ntuple->Draw("Etarget");

  // Draw Ltarget histogram in the pad 2
  c1->cd(2);
  ntuple->Draw("Ltarget");

  // Draw Edet histogram in the pad 
  c1->cd(3);
  //set logarithmic scale for y
  //gPad->SetLogy(1);
  ntuple->Draw("Edet");

  // Draw Ldet histogram in the pad 4
  c1->cd(4);
  //set logarithmic scale for y
  //gPad->SetLogy(1); 
  ntuple->Draw("Ldet");
}
