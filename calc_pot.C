// run this script over WC checkout files.

void calc_pot(const char* filename){ 
  
  TFile *file = new TFile(filename);
  TTree *pot_tree = (TTree*)file->Get("wcpselection/T_pot");
  
  Double_t pot_tor875;
  Double_t pot_tor875good;
  
  pot_tree->SetBranchAddress("pot_tor875", &pot_tor875);
  pot_tree->SetBranchAddress("pot_tor875good", &pot_tor875good);
  
  double totalPOT=0;
  double totalPOTgood=0;
  for(int i=0; i<pot_tree->GetEntries(); i++){
    pot_tree->GetEntry(i);

    totalPOT+=pot_tor875;
    totalPOTgood+=pot_tor875good;
  }
  cout<<"total POT based on pot_tor875: "<<totalPOT<<endl;
  cout<<"total POT based on pot_tor875good: "<<totalPOTgood<<endl;

}
