void plot_ppfx_weight(){
  
  auto file = TFile::Open("/pnfs/uboone/scratch/users/jjo/v08_00_00_66/checkout_prodgenie_numi_intinsic_nue_overlay_CV_KLStudy_nominal/checkout_prodgenie_numi_intinsic_nue_overlay_CV_KLStudy_nominal.root");


  auto t = (TTree*)file->Get("wcpweights/T_wgt");
  // t->Show(0);
  // t->Print();

  auto mcweight = new map<string,vector<float> >;
  t->SetBranchAddress("mcweight", &mcweight);

  TH1D *h = new TH1D("h","", 100,0,3);

  //int n=0;
  for(int i=0; i<t->GetEntries(); i++){
    t->GetEntry(i);

    //if (mcweight->size()>0 && n<3) { // check first three entries with valid weights
    if (mcweight->size()>0) { // check first three entries with valid weights
      //cout << "------ total size: " << mcweight->size() << endl;
      //n ++;

      /*
      for(auto const& e: *mcweight){
        cout << e.first << " " << e.second.size() << endl;
      }
      */

      for(auto const& e: *mcweight){
	if(e.first == "nucleoninexsec_FluxUnisim"){
	//if(e.first == "kminus_PrimaryHadronNormalization"){
	  for(float f: e.second)
	    h->Fill(f);
	}

      }


    }
  }

  TCanvas *c = new TCanvas("c","",800,600);
  c->cd();
  h->Draw();
  c->Print("checkout_prodgenie_numi_intinsic_nue_overlay_CV_KLStudy_nominal_ppfx_think_PPFXThinKaon.pdf");
}
