void get_RSEList(const char* filename){
  
  TFile *file = new TFile(filename);
  TTree *eval_tree = (TTree*)file->Get("wcpselection/T_eval");
  TTree *KINEvars_tree = (TTree*)file->Get("wcpselection/T_KINEvars");
  TTree *BDTvars_tree = (TTree*)file->Get("wcpselection/T_BDTvars");
  
  int run;
  int subrun;
  int event;
  
  eval_tree->SetBranchAddress("run", &run);
  eval_tree->SetBranchAddress("subrun", &subrun);
  eval_tree->SetBranchAddress("event", &event);

  float kine_reco_Enu;

  KINEvars_tree->SetBranchAddress("kine_reco_Enu", &kine_reco_Enu);

  float numu_cc_flag;
  float numu_score;

  BDTvars_tree->SetBranchAddress("numu_cc_flag", &numu_cc_flag);
  BDTvars_tree->SetBranchAddress("numu_score", &numu_score);
  
  
  FILE *txt;
  txt=fopen("nu_overlay_run1_RSE.list", "w");

  int runnum=0;
  int subrunnum=0;
  int eventnum=0;
  
  for(int i=0; i<eval_tree->GetEntries(); i++){
    eval_tree->GetEntry(i);
    KINEvars_tree->GetEntry(i);
    BDTvars_tree->GetEntry(i);

    if(!(numu_cc_flag>=0 && numu_score>0.9)) //numuCC cut
      continue;
    
    if(run!=runnum || subrun!=subrunnum || eventnum!=event){
      fprintf(txt, "%i %i %i %f\n", run, subrun, event, kine_reco_Enu);
      runnum=run;
      subrunnum=subrun;
      eventnum=event;
    }
  }
  fclose(txt);
  cout<<"total events: "<<eval_tree->GetEntries()<<endl;
  
}
