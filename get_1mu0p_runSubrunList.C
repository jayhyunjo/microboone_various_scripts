void get_1mu0p_runSubrunList(const char* filename){
  
  TFile *file = new TFile(filename);

  TTree *eval_tree = (TTree*)file->Get("wcpselection/T_eval");
  TTree *KINEvars_tree = (TTree*)file->Get("wcpselection/T_KINEvars");
  TTree *BDTvars_tree = (TTree*)file->Get("wcpselection/T_BDTvars");
  
  int run;
  int subrun;
  int event;
  bool match_isFC;

  eval_tree->SetBranchAddress("run", &run);
  eval_tree->SetBranchAddress("subrun", &subrun);
  eval_tree->SetBranchAddress("event", &event);
  eval_tree->SetBranchAddress("match_isFC", &match_isFC);

  std::vector<float> *kine_energy_particle=0;
  std::vector<int> *kine_energy_info=0;
  std::vector<int> *kine_particle_type=0;
  float kine_reco_Enu;

  KINEvars_tree->SetBranchAddress("kine_energy_particle", &kine_energy_particle);
  KINEvars_tree->SetBranchAddress("kine_energy_info", &kine_energy_info);
  KINEvars_tree->SetBranchAddress("kine_particle_type", &kine_particle_type);
  KINEvars_tree->SetBranchAddress("kine_reco_Enu", &kine_reco_Enu);

  float numu_cc_flag;
  float nue_score;
  float numu_score;

  BDTvars_tree->SetBranchAddress("numu_cc_flag", &numu_cc_flag);
  BDTvars_tree->SetBranchAddress("nue_score", &nue_score);
  BDTvars_tree->SetBranchAddress("numu_score", &numu_score);

  FILE *txt;
  TString outfiles_name;
  txt=fopen("MC_1mu0p_run_subrun.list", "w");

  int runnum=0;
  int subrunnum=0;
  cout<<"total events: "<<KINEvars_tree->GetEntries()<<endl;

  for(int i=0; i<KINEvars_tree->GetEntries(); i++){
    //cout<<"i: "<<i<<endl;
    eval_tree->GetEntry(i);
    KINEvars_tree->GetEntry(i);
    BDTvars_tree->GetEntry(i);

    //cout<<numu_cc_flag<<endl;
    //cout<<nue_score<<endl;
    //cout<<kine_reco_Enu<<endl;

    if(numu_cc_flag>=0 && numu_score>0.9 && match_isFC==true){      
      int Nproton=0;
      int Npion=0;
      for(size_t i=0; i<kine_energy_particle->size(); i++){
	int pdgcode = kine_particle_type->at(i);
	if(abs(pdgcode)==2212 && kine_energy_particle->at(i)>35) Nproton++; // KE threshold: 50 MeV, 1.5 cm?
	if(abs(pdgcode)==211 && kine_energy_particle->at(i)>10) Npion++; // KE threshold: 10 MeV 
      }
      if(Nproton==0) {
	if(run!=runnum || subrun!=subrunnum){
	  fprintf(txt, "%i %i %i\n", run, subrun, event);
	  runnum=run;
	  subrunnum=subrun;
	}
      }// if Nproton==0
    } //if nueCC

  }

  fclose(txt);
  
}
