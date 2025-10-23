void print_knob2(){
  auto file = TFile::Open("/pnfs/uboone/scratch/users/jjo/v08_00_00_55/checkout_prodgenie_numi_overlay_cv_run2_FHC_TEST2/port/reco/57100602_95/checkout.root");
  auto t = (TTree*)file->Get("wcpweights/T_wgt");
  // t->Show(0);
  // t->Print();

  auto mcweight = new map<string,vector<float> >;
  t->SetBranchAddress("mcweight", &mcweight);

  TH1F* h = new TH1F("h", "", 100,0.5,1.5);

  for(int i=0; i<t->GetEntries(); i++){
    t->GetEntry(i);
    if (mcweight->size()>0) {
      cout << mcweight->size() << endl;

      for(auto const& e: *mcweight){
        cout << e.first << " " << e.second.size() << endl;

	if(e.first=="kminus_PrimaryHadronNormalization"){
	  for(int i=0; i<e.second.size();i++){
	    h->Fill(e.second[i]);
	  }
	}

      }
    }
  }

  TCanvas *c1 = new TCanvas("c1","", 800,600);
  h->Draw();
  c1->Print("test_new.pdf");
}
