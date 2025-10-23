void get_nue_RSEList(const char* filename){
  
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

  Float_t kine_reco_Enu;
  std::vector<float> *kine_energy_particle=0;
  std::vector<int> *kine_energy_info=0;
  std::vector<int> *kine_particle_type=0;
  Float_t kine_reco_add_energy;

  KINEvars_tree->SetBranchAddress("kine_reco_Enu", &kine_reco_Enu);
  KINEvars_tree->SetBranchAddress("kine_energy_particle", &kine_energy_particle);
  KINEvars_tree->SetBranchAddress("kine_energy_info", &kine_energy_info);
  KINEvars_tree->SetBranchAddress("kine_particle_type", &kine_particle_type);
  KINEvars_tree->SetBranchAddress("kine_reco_add_energy", &kine_reco_add_energy);

  float numu_cc_flag;
  float numu_score;
  float nue_score;

  BDTvars_tree->SetBranchAddress("numu_cc_flag", &numu_cc_flag);
  BDTvars_tree->SetBranchAddress("numu_score", &numu_score);
  BDTvars_tree->SetBranchAddress("nue_score", &nue_score);
  
  
  FILE *txt;
  txt=fopen("nue_RSE_near_PC.list", "w");

  int runnum=0;
  int subrunnum=0;
  int eventnum=0;

  int nEvents=0;

  for(int i=0; i<eval_tree->GetEntries(); i++){
    eval_tree->GetEntry(i);
    KINEvars_tree->GetEntry(i);
    BDTvars_tree->GetEntry(i);

    double reco_Enu_corr = 0;
    if (kine_reco_Enu > 0){
      for ( size_t j=0;j!= kine_energy_particle->size();j++){
	if (kine_energy_info->at(j) == 2 && kine_particle_type->at(j) == 11){
	  reco_Enu_corr +=  kine_energy_particle->at(j) * 0.95;
	}else{
	  reco_Enu_corr +=  kine_energy_particle->at(j);
	}
      }
      reco_Enu_corr += kine_reco_add_energy;
    }
    kine_reco_Enu = reco_Enu_corr;


    if(
       (numu_cc_flag>=0 && nue_score>7)
       &&
       //(kine_reco_Enu<600)
       (kine_reco_Enu>=600 && kine_reco_Enu<800)
       //(kine_reco_Enu>=800 && kine_reco_Enu<2500)
       &&
       !(match_isFC)
       )
      {
	if(run!=runnum || subrun!=subrunnum || eventnum!=event){
	  fprintf(txt, "%i %i %i %f\n", run, subrun, event, kine_reco_Enu);
	  runnum=run;
	  subrunnum=subrun;
	  eventnum=event;
	  nEvents++;
	}
      }

  }
  fclose(txt);
  cout<<"total events: "<<eval_tree->GetEntries()<<endl;
  cout<<"selected nueCC events: "<<nEvents<<endl;
  
}


