void get_runSubrunList(const char* filename){
  
  TFile *file = new TFile(filename);
  TTree *eval_tree = (TTree*)file->Get("wcpselection/T_eval");
  
  int run;
  int subrun;
  int event;
  
  eval_tree->SetBranchAddress("run", &run);
  eval_tree->SetBranchAddress("subrun", &subrun);
  eval_tree->SetBranchAddress("event", &event);

  FILE *txt;
  TString outfiles_name;
  txt=fopen("run_subrun.list", "w");

  int runnum=0;
  int subrunnum=0;
  for(int i=0; i<eval_tree->GetEntries(); i++){
    eval_tree->GetEntry(i);

    if(run!=runnum || subrun!=subrunnum){
      fprintf(txt, "%i %i\n", run, subrun);
      runnum=run;
      subrunnum=subrun;
    }
  }
  fclose(txt);
  cout<<"total events: "<<eval_tree->GetEntries()<<endl;
  
}
