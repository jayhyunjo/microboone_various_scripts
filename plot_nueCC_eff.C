#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <utility>

#include "TROOT.h"
#include "TApplication.h"
#include "TCanvas.h"
#include "TImage.h"
#include "TGraphErrors.h"
#include "TGraphAsymmErrors.h" 
#include "TAxis.h"
#include "TLegend.h"
#include "TMath.h"
#include "TH1F.h"
#include "TFile.h"
#include "TTree.h"
#include "TStyle.h"
#include "THStack.h"
#include "TLegend.h"
#include "TString.h"
#include "TLine.h"
#include "TPDF.h"
#include "TF1.h"
#include "TMatrixD.h"
#include "TPaveText.h"

using namespace std;

float eff_error(float s, float sigma_s, float b, float sigma_b)
{
  if(s+b==0) return 0;
  return TMath::Sqrt( TMath::Power(sigma_s*b/((s+b)*(s+b)), 2) + TMath::Power(sigma_b*s/((s+b)*(s+b)),2) );
}


void plot_nueCC_eff()
{
  
  //Float_t xbins_true[11] = {200,400,600,800,1000,1200,1400,1600,1800,2000,2200}; // MeV Enu 
  Float_t xbins_true[26] = {100,200,300,400,500,600,700,800,900,1000,1100,1200,1300,1400,1500,1600,1700,1800,1900,2000,2100,2200,2300,2400,2500,2600}; // MeV Enu 
  //Float_t xbins_true[11] = {200,600,1000,1400,1800,2200,2600,3000,3400,3800,4200}; // MeV Enu 
  //Float_t xbins_true[11] = {200, 540, 705, 805, 920, 1050, 1200, 1375, 1570, 2050, 4000}; // MeV Enu 
  //Float_t xbins_true[21] = {-1, -0.9, -0.8, -0.7, -0.6, -0.5, -0.4, -0.3, -0.2, -0.1, 0, 0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9, 1.0}; // MeV costheta 

  //Float_t xbins_true[12] = {106, 226, 296, 386, 505, 577, 659, 753, 861, 984, 1285, 2506}; // MeV Emu
  //Float_t xbins_true[12] = {30, 100, 150, 225, 275, 336, 411, 502, 614, 750, 1120, 2500}; // MeV Ehad
  //Float_t xbins_true[9] = {30, 150, 275, 411, 502, 614, 750, 1120, 2500}; // MeV Ehad
  //Float_t xbins_true[11] = {200, 400, 600, 800, 1000, 1200, 1400, 1600, 2000, 2500, 4000};

  //Int_t Nbins = 10; // Enu
  Int_t Nbins = 25; // Enu
  //Int_t Nbins = 20;

  TFile* file1 = new TFile("/pnfs/uboone/persistent/users/jjo/processed_chekcout_rootfiles/bnb/run1/cv/checkout_prodgenie_bnb_intrinsic_nue_overlay_run1.root");

  TTree* T_eval1 = (TTree*)file1->Get("wcpselection/T_eval");
  TTree* T_PFeval1 = (TTree*)file1->Get("wcpselection/T_PFeval");
  TTree* T_BDTvars1 = (TTree*)file1->Get("wcpselection/T_BDTvars");

  Bool_t match_isFC;
  Float_t weight_spline;
  Float_t weight_cv;
  Bool_t truth_isCC;
  Int_t truth_nuPdg;
  Bool_t truth_vtxInside;
  Float_t truth_nuEnergy;
  Float_t truth_energyInside;
  Float_t match_completeness_energy;


  T_eval1->SetBranchStatus("*",0);
  T_eval1->SetBranchStatus("match_isFC",1);
  T_eval1->SetBranchStatus("weight_spline",1);
  T_eval1->SetBranchStatus("weight_cv",1);
  T_eval1->SetBranchStatus("truth_isCC",1);
  T_eval1->SetBranchStatus("truth_nuPdg",1);
  T_eval1->SetBranchStatus("truth_vtxInside",1);
  T_eval1->SetBranchStatus("truth_nuEnergy",1);
  T_eval1->SetBranchStatus("truth_energyInside",1);
  T_eval1->SetBranchStatus("match_completeness_energy",1);

  T_eval1->SetBranchAddress("match_isFC", &match_isFC);
  T_eval1->SetBranchAddress("weight_spline",&weight_spline);
  T_eval1->SetBranchAddress("weight_cv", &weight_cv);
  T_eval1->SetBranchAddress("truth_isCC",&truth_isCC);
  T_eval1->SetBranchAddress("truth_nuPdg", &truth_nuPdg);
  T_eval1->SetBranchAddress("truth_vtxInside", &truth_vtxInside);
  T_eval1->SetBranchAddress("truth_nuEnergy",&truth_nuEnergy);
  T_eval1->SetBranchAddress("truth_energyInside",&truth_energyInside);
  T_eval1->SetBranchAddress("match_completeness_energy",&match_completeness_energy);
  

  Int_t truth_nuScatType;
  Float_t truth_showerMomentum[4];

  T_PFeval1->SetBranchStatus("*",0);
  T_PFeval1->SetBranchStatus("truth_nuScatType", 1);
  T_PFeval1->SetBranchStatus("truth_showerMomentum", 1);
  T_PFeval1->SetBranchAddress("truth_nuScatType", &truth_nuScatType);
  T_PFeval1->SetBranchAddress("truth_showerMomentum", &truth_showerMomentum[0]);

  Float_t numu_cc_flag;
  Float_t nue_score;

  T_BDTvars1->SetBranchStatus("*",0);
  T_BDTvars1->SetBranchStatus("numu_cc_flag",1);
  T_BDTvars1->SetBranchStatus("nue_score",1);

  T_BDTvars1->SetBranchAddress("numu_cc_flag",&numu_cc_flag);
  T_BDTvars1->SetBranchAddress("nue_score", &nue_score);


  TH1F* hQEpass_w = new TH1F("hQEpass_w", "", Nbins, xbins_true);
  TH1F* hQEpass_w2 = new TH1F("hQEpass_w2", "", Nbins, xbins_true);
  TH1F* hQEfail_w = new TH1F("hQEfail_w", "", Nbins, xbins_true);
  TH1F* hQEfail_w2 = new TH1F("hQEfail_w2", "", Nbins, xbins_true);

  for(int i=0; i<T_eval1->GetEntries(); i++)
    {
      T_eval1->GetEntry(i);
      T_PFeval1->GetEntry(i);
      T_BDTvars1->GetEntry(i);
      TLorentzVector showerMomentum(truth_showerMomentum[0], truth_showerMomentum[1], truth_showerMomentum[2], truth_showerMomentum[3]);
      Float_t shower_costheta = TMath::Cos(showerMomentum.Theta());

      //Float_t XaxisVar = truth_nuEnergy - truth_showerMomentum[3]*1000;
      //Float_t XaxisVar = truth_showerMomentum[3]*1000;
      Float_t XaxisVar = truth_nuEnergy; // Enu
      //Float_t XaxisVar = shower_costheta;

      //if(truth_nuPdg==12 && truth_isCC==1 && truth_vtxInside==1 && truth_nuEnergy<=4000 && truth_nuEnergy>200)
      if(truth_nuPdg==12 && truth_isCC==1 && truth_vtxInside==1 && truth_nuEnergy<=4000)
	{
	  if(numu_cc_flag>=0 && nue_score>7 && match_completeness_energy>0.1*truth_energyInside)// && !match_isFC)
	    {
	      hQEpass_w->Fill(XaxisVar, weight_cv*weight_spline);
	      hQEpass_w2->Fill(XaxisVar, pow(weight_cv*weight_spline, 2));
	    }
	  else
	    {
	      hQEfail_w->Fill(XaxisVar, weight_cv*weight_spline);
	      hQEfail_w2->Fill(XaxisVar, pow(weight_cv*weight_spline, 2));
	    }
	}
    }

  TH1F* hQEeff = new TH1F("hQEeff", "", Nbins, xbins_true);
  hQEeff->Add(hQEpass_w, 1);
  TH1F* hQEtotal = (TH1F*)hQEeff->Clone("hQEtotal");
  hQEtotal->Add(hQEfail_w, 1);
  hQEeff->Divide(hQEtotal);

  cout<<"Total: "<<hQEtotal->Integral()<<endl;
  cout<<"pass: "<<hQEpass_w->Integral()<<endl;

  for(int i=1; i<=hQEeff->GetNbinsX(); i++)
    {
      float s = hQEpass_w->GetBinContent(i);
      float sigma_s = TMath::Sqrt(hQEpass_w2->GetBinContent(i));
      float b = hQEfail_w->GetBinContent(i);
      float sigma_b = TMath::Sqrt(hQEfail_w2->GetBinContent(i));
      hQEeff->SetBinError(i, eff_error(s, sigma_s, b, sigma_b));
      std::cout<<i<<" "<<hQEeff->GetBinCenter(i)<<" "<<hQEeff->GetBinContent(i)<<" "<<eff_error(s, sigma_s, b, sigma_b)<<std::endl;
    } 

  gROOT->ProcessLine(".x DrawOption.cc");
  gStyle->SetLegendBorderSize(0);
  gStyle->SetLegendFillColor(0);
  gStyle->SetLegendFont(132);
  gStyle->SetLegendTextSize(0.04);

  TCanvas* canv = new TCanvas("canv","canv",1200,900);
  hQEeff->Draw("P");
  hQEeff->SetLineWidth(2);
  hQEeff->GetYaxis()->SetTitle("#nu_{e}CC efficiency");

  hQEeff->GetYaxis()->SetTitleSize(0.05);
  hQEeff->GetYaxis()->SetTitleFont(132);
  hQEeff->GetYaxis()->SetTitleOffset(0.90);
  hQEeff->GetYaxis()->SetLabelFont(132);
  hQEeff->GetYaxis()->SetLabelSize(0.05);
  hQEeff->GetYaxis()->SetRangeUser(0.0,1.0);
  hQEeff->GetYaxis()->SetNdivisions(505);

  hQEeff->GetXaxis()->SetTitle("True E_{#nu} (MeV)"); // Enu
  //hQEeff->GetXaxis()->SetTitle("True shower cos#theta");

  hQEeff->GetXaxis()->SetTitleSize(0.05);
  hQEeff->GetXaxis()->SetTitleFont(132);
  hQEeff->GetXaxis()->SetLabelFont(132);
  hQEeff->GetXaxis()->SetLabelSize(0.05);
  hQEeff->GetXaxis()->SetTickSize(0.04);
  hQEeff->GetXaxis()->SetTitleOffset(0.9);
  hQEeff->SetLineColor(kRed);

  canv->Print("nueCC_eff_Enu.pdf"); // Enu
  //canv->Print("nueCC_eff_costheta.pdf");

  /*
  //TLegend* legend = new TLegend(0.5, 0.2, 0.8, 0.45); // Enu
  TLegend* legend = new TLegend(0.2, 0.6, 0.5, 0.85); // shower costheta
  legend->AddEntry(hQEeff, "CCQE", "lp");
  legend->AddEntry(hRESeff, "CCRES", "lp");
  legend->AddEntry(hMECeff, "CCMEC", "lp");
  legend->AddEntry(hDISeff, "CCDIS", "lp");
  legend->AddEntry(hOTHEReff, "CCothers", "lp");
  legend->Draw();
  */

}
