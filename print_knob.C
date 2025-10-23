void print_knob(){

  auto file = TFile::Open("/pnfs/uboone/scratch/users/jjo/v08_00_00_64/checkout_prodgenie_numi_overlay_CV_run1.root");

  auto t = (TTree*)file->Get("wcpweights/T_wgt");
  // t->Show(0);
  // t->Print();

  auto mcweight = new map<string,vector<float> >;
  t->SetBranchAddress("mcweight", &mcweight);

  int n=0;
  for(int i=0; i<t->GetEntries(); i++){
    t->GetEntry(i);

    if (mcweight->size()>0 && n<3) { // check first three entries with valid weights
      cout << "------ total size: " << mcweight->size() << endl;
      n ++;

      for(auto const& e: *mcweight){
        cout << e.first << " " << e.second.size() << endl;
      }
    }
  }


  

}
