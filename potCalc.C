#include <iostream>
#include <TFile.h>
#include <TTree.h>
#include <TDirectory.h>

void potCalc(const char* filePath) {
  // Open the ROOT file
  TFile* file = TFile::Open(filePath);

  // Check if the file is successfully opened
  if (!file || file->IsZombie()) {
    std::cerr << "Error: Could not open file!" << std::endl;
    return;
  }

  // Access the directory named 'wcpselection'
  TDirectory* dir = (TDirectory*)file->Get("wcpselection");
  if (!dir) {
    std::cerr << "Error: Directory 'wcpselection' not found!" << std::endl;
    return;
  }

  // Access the TTree named 'T_pot'
  TTree* tree = (TTree*)dir->Get("T_pot");
  if (!tree) {
    std::cerr << "Error: TTree 'T_pot' not found!" << std::endl;
    return;
  }

  // Variable to hold the value of pot_tor875
  double pot_tor875;
  // Set branch address
  tree->SetBranchAddress("pot_tor875", &pot_tor875);

  // Sum the values of pot_tor875
  double sum = 0.0;
  Long64_t nEntries = tree->GetEntries();
  for (Long64_t i = 0; i < nEntries; ++i) {
    tree->GetEntry(i);
    sum += pot_tor875;
  }

  // Print the result
  std::cout << "Sum of pot_tor875: " << sum << std::endl;

  // Close the file
  file->Close();
}
