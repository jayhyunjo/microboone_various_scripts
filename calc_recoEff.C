void calc_recoEff(const char* filename){
  
  TFile *file = new TFile(filename);
  TTree *PFeval_tree = (TTree*)file->Get("wcpselection/T_PFeval");
  
  Float_t reco_nuvtxX;
  
  PFeval_tree->SetBranchAddress("reco_nuvtxX", &reco_nuvtxX);
  
  double nGoodReco=0;

  for(int i=0; i<PFeval_tree->GetEntries(); i++){
    PFeval_tree->GetEntry(i);
    std::cout<<reco_nuvtxX<<std::endl;
    if(reco_nuvtxX!=-1) nGoodReco++;
  }
  cout<<"total events: "<<PFeval_tree->GetEntries()<<endl;
  cout<<"events with reco info: "<<nGoodReco<<endl;

}
