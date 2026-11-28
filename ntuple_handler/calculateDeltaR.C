/*
Adding a branch (here dr_ph) to multiple TTrees in multiple root files: $ root -l -q calculateDeltaR.C
Script was tested and used with Root 6.32, on lxplus. Should work on other systems too.
This root script came through a lot of troubles and pains because ROOT doesn't allow many things. This script updates ROOT files; ideally one should clone and create new files.  
*/


#include <TFile.h>
#include <TSystem.h>
#include <TKey.h>
#include <TTree.h>
#include <TLorentzVector.h>
#include <vector>
#include "TROOT.h"

void calculateDeltaR() {
    const char* directory = ".";   // Running from current directory as the ROOT files

    // Open the directory using TSystem
    void *dirp = gSystem->OpenDirectory(directory); 
    const char *filename;
    while ((filename = gSystem->GetDirEntry(dirp))) {
        TString fname = TString(filename);
        if (!fname.EndsWith(".root")) continue;
        std::cout<<">>>|||||Processing File: "<< fname << "||||||||>>>"<< std::endl;
        // Open the ROOT file
        TFile *file = new TFile(fname, "UPDATE");
        if (!file || file->IsZombie()) {
            std::cerr << "Error opening file: " << fname << std::endl;
            delete file;
            continue;
        }

        // Iterate over all keys (objects) in the file
        int count=0;    // Counter for each time it runs over TTrees, otherwise the script finds new instance of TTrees (nominal, 2 in root) and re-runs infinitely.
        
        TList& keys = *file->GetListOfKeys();
         // Iterate over all keys (objects) in the file
        int treeCount = file->GetNkeys(); 
        
        std::cout << "Total number of TTrees in the file: " << treeCount << std::endl;   // Used as check on number of TTrees

        
        for(TObject *obj: keys) {     // running TObject within for loop. Most recommended method for ROOT latest. 

            std::cout<<"COUNT = "<< count++ <<std::endl;   // Keeping count of Trees
            if (count > treeCount) break;                 // to check against total trees, not to run infinitely
            auto key = (TKey*)obj;
            
            TClass *cl = gROOT->GetClass(key->GetClassName());    
            if (!cl->InheritsFrom("TTree")) continue;
 
            TTree *tree = (TTree*)key->ReadObj();


            std::cout << "Processing TTree: " << tree->GetName() << std::endl;
            // Set up variables to hold the photon properties
            std::vector<float> *ph_pt = 0;    // These were tried as nullptr, but that doesn't help apparently. One got null passee error.
            std::vector<float> *ph_eta = 0;
            std::vector<float> *ph_phi = 0;
            std::vector<float> *ph_e = 0;

            // Set branch addresses
            tree->SetBranchAddress("ph_pt", &ph_pt);
            tree->SetBranchAddress("ph_eta", &ph_eta);
            tree->SetBranchAddress("ph_phi", &ph_phi);
            tree->SetBranchAddress("ph_e", &ph_e);

            // Create a new branch for the dr_ph
            Double_t dr_ph;
            TBranch *branch = tree->Branch("dr_ph", &dr_ph, "dr_ph/D");

            // Loop over all entries in the tree
            for (Long64_t i = 0; i < tree->GetEntries(); ++i) {
                tree->GetEntry(i);

                TLorentzVector ph0, ph1;
                ph0.SetPtEtaPhiE(ph_pt->at(0), ph_eta->at(0), ph_phi->at(0), ph_e->at(0));
                ph1.SetPtEtaPhiE(ph_pt->at(1), ph_eta->at(1), ph_phi->at(1), ph_e->at(1));
                dr_ph = ph0.DeltaR(ph1);
                std::cout<<"DR value: "<< dr_ph<< std::endl;
                branch->Fill();
            }

            // Write changes to the tree and file
            tree->Write("", TObject::kOverwrite);      // Important line to Overwrite the TTree; Commenting out this line won't do anything to the ROOT file, but execute the rest steps just fine, like calculation etc.
            std::cout << "Finished processing TTree: " << tree->GetName() << std::endl;
            //tree->Write();
            
        } 

        // Closing the file
        file->Close();    
        delete file;
        std::cout << "Closed and saved file: " << fname << std::endl;
    }
}
