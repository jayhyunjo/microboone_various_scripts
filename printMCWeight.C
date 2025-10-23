void printMCWeight() {
  // Step 1: Open the ROOT file
  TFile *file = TFile::Open("/pnfs/uboone/overlay/uboone/root-tuple/prod_v08_00_00_69/run5_NuMI_dirt_overlay_WCntuples/ana/00/02/56/22/reco_stage_2_hist_828d6d96-9932-4978-9048-e0456e8796fa_merge_20230802105740.root");
  if (!file || file->IsZombie()) {
    std::cerr << "Error: cannot open file!" << std::endl;
    return;
  }

  // Step 2: Navigate to the directory 'wcpweights'
  TDirectory *dir = (TDirectory*)file->Get("wcpweights");
  if (!dir) {
    std::cerr << "Error: cannot find directory 'wcpweights'!" << std::endl;
    file->Close();
    return;
  }

  // Step 3: Get the TTree 'T_wgt'
  TTree *tree = (TTree*)dir->Get("T_wgt");
  if (!tree) {
    std::cerr << "Error: cannot find TTree 'T_wgt'!" << std::endl;
    file->Close();
    return;
  }

  // Step 4: Set up the branch for reading
  std::map<std::string, std::vector<float>>* mcweight = 0;
  tree->SetBranchAddress("mcweight", &mcweight);

  // Step 5: Loop over entries and print the contents of 'mcweight'
  for (Long64_t i = 0; i < tree->GetEntries(); i++) {
    tree->GetEntry(i);
    for (const auto &pair : *mcweight) {
      std::cout << "Key: " << pair.first << "\nValues: ";
      for (const auto &val : pair.second) {
	std::cout << val << " ";
      }
      std::cout << "\n";
    }
  }

  // Close the file
  file->Close();
}
