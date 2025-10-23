void print_knob_numi(){
  auto file = TFile::Open("/pnfs/uboone/scratch/users/jjo/v08_00_00_69/oscana_prod/run2/fullosc_overlay/rhc/out/69716907_117/reco_stage_2_hist_cf969c52-480d-42c3-b320-a4db2496f389.root ");
  auto t = (TTree*)file->Get("wcpweights/T_wgt");
  // t->Show(0);
  // t->Print();

  auto mcweight = new map<string,vector<float> >;
  t->SetBranchAddress("mcweight", &mcweight);

  int n=0;
  for(int i=0; i<t->GetEntries(); i++){

    // if (n>10) break;

    t->GetEntry(i);
    // cout << mcweight->size() << endl;
    // if ( !(mcweight->size()==32 or mcweight->size()==31 or mcweight->size()==0) ) 
    {
      cout << "=== " <<  mcweight->size() << endl;
      n ++;

      for(auto const& e: *mcweight){
         cout << e.first << " " << e.second.size() << endl;

         if( e.first=="kminus_PrimaryHadronNormalization" ) {
           int ssize = e.second.size();
           cout<<" win ---> Total flux weight size: "<<ssize<<endl;
           /*
	   for(int idx=0; idx<ssize; idx++) {
	     cout<<" win ------> "<<idx<<"\t"<<e.second.at(idx)<<endl;
           }
	   */
         }
          
      }
    }
  }


  

}
