#include <iostream>
#include <fstream>
#include <TFile.h>
#include <TTree.h>
#include <TDirectory.h>

void ExtractRunSubrun() {
  // Open the ROOT file
  TFile *file = TFile::Open("checkout_bnb_ext_run4b_bdtconverted_convertcved.root");
  if (!file || file->IsZombie()) {
    std::cerr << "Error opening file!" << std::endl;
    return;
  }

  // Navigate to the TDirectory and get the TTree
  TDirectory *dir = (TDirectory*)file->Get("wcpselection");
  if (!dir) {
    std::cerr << "TDirectory 'wcpselection' not found!" << std::endl;
    return;
  }
  TTree *tree = (TTree*)dir->Get("T_pot");
  if (!tree) {
    std::cerr << "TTree 'T_pot' not found!" << std::endl;
    return;
  }

  // Set up variables to hold the data and set the branch addresses
  Int_t runNo, subRunNo;
  tree->SetBranchAddress("runNo", &runNo);
  tree->SetBranchAddress("subRunNo", &subRunNo);

  // Open a text file to write the output
  std::ofstream outFile("run_subrun_list.txt");
  if (!outFile.is_open()) {
    std::cerr << "Error opening output file!" << std::endl;
    return;
  }

  // Loop over the entries of the tree
  Long64_t nEntries = tree->GetEntries();
  for (Long64_t i = 0; i < nEntries; ++i) {
    // Get the current entry
    tree->GetEntry(i);

    // Write the runNo and subrunNo to the text file
    outFile << runNo << " " << subRunNo << std::endl;
  }

  // Clean up
  outFile.close();
  file->Close();
  //delete file;
}

