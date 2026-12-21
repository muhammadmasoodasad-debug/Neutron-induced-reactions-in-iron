// ROOT macro for B4e neutron simulation histograms
// Run: root[0] .x plotHisto.C

{
  gROOT->Reset();
  gROOT->SetStyle("Plain");

  TFile f("B4neutron.root");

  // Canvas 1: per-event volume totals (2x2)
  TCanvas* c1 = new TCanvas("c1", "Per-event totals", 20, 20, 1000, 1000);
  c1->Divide(2,2);

  c1->cd(1); ((TH1D*)f.Get("Etarget"))->Draw("HIST");
  c1->cd(2); ((TH1D*)f.Get("Edet"))->Draw("HIST");
  c1->cd(3); ((TH1D*)f.Get("Ltarget"))->Draw("HIST");
  c1->cd(4); ((TH1D*)f.Get("Ldet"))->Draw("HIST");

  // Canvas 2: depth-resolved physics (1x3)
  TCanvas* c2 = new TCanvas("c2", "Depth-resolved physics", 50, 50, 1400, 500);
  c2->Divide(3,1);

  // Energy loss vs depth in IronTarget
  c2->cd(1);
  TH1D* hELoss = (TH1D*)f.Get("EnergyLossVsZ");
  hELoss->SetTitle("Energy Loss vs Depth (IronTarget)");
  hELoss->GetXaxis()->SetTitle("Depth (mm)");
  hELoss->GetYaxis()->SetTitle("dE [MeV] (summed over all events)");
  hELoss->Draw("HIST");

  // Bragg curve in BPolyDetector
  c2->cd(2);
  TH1D* hBragg = (TH1D*)f.Get("BraggCurve");
  hBragg->SetTitle("Bragg Curve (BPolyDetector)");
  hBragg->GetXaxis()->SetTitle("Depth (cm)");
  hBragg->GetYaxis()->SetTitle("dE [MeV] (summed over all events)");
  hBragg->SetLineColor(kRed);
  hBragg->Draw("HIST");

  // Range distribution
  c2->cd(3);
  TH1D* hRange = (TH1D*)f.Get("Range");
  hRange->SetTitle("Range of Charged Secondaries (BPolyDetector)");
  hRange->GetXaxis()->SetTitle("Range (cm)");
  hRange->GetYaxis()->SetTitle("Counts");
  hRange->SetLineColor(kBlue);
  hRange->Draw("HIST");
}
