// -*- C++ -*-
#include "Rivet/Analysis.hh"
#include "Rivet/Projections/FinalState.hh"
#include "Rivet/Projections/ChargedFinalState.hh"
#include "Rivet/Projections/FastJets.hh"
#include "Rivet/Projections/LeadingParticlesFinalState.hh"
#include "Rivet/Projections/VetoedFinalState.hh"
#include "Rivet/Projections/IdentifiedFinalState.hh"
#include "Rivet/Projections/DressedLeptons.hh"
#include "Rivet/Projections/UnstableParticles.hh"
#include "Rivet/Projections/PartonicTops.hh"
#include "Rivet/Projections/PromptFinalState.hh"
#include "Rivet/Projections/JetAlg.hh"
#include "stdio.h"


namespace Rivet {

  /// @brief: ttbar + gamma at 13 TeV
  class tty_NLO_diffcross_ATLAS_TEST : public Analysis {
  public:


    /// Constructor
    DEFAULT_RIVET_ANALYSIS_CTOR(tty_NLO_diffcross_ATLAS_TEST);


    /// Book histograms and initialise projections before the run--------------------------------------------------------------
    void init() {
    

      std::cout<< " INSIDE INIT METHOD " <<std::endl; 
      // Set default running mode to 3 (all)
      _mode = 2;

      // Get running mode
      if ( getOption("LMODE") == "SINGLE" )   _mode = 1;
      if ( getOption("LMODE") == "DILEPTON" ) _mode = 2;
      if ( getOption("LMODE") == "ALL" )      _mode = 3;

      Cut eta_full = Cuts::abseta < 5.0 && Cuts::pT >= 100.*MeV;
      Cut eta_lep  = Cuts::abseta < 2.5;

      Cut lepCuts  = Cuts::abseta < 2.5 && Cuts::pT >= 25*GeV;

      // Initialise and register PROJECTIONS
      // All final state particles
      const FinalState fs;
      declare(FinalState(eta_full), "FS");

      // Charged particles for signal photon isolation
      ChargedFinalState cfs(fs);
      declare(cfs, "CFS");

      // Signal photons
      PromptFinalState photons(Cuts::abspid == PID::PHOTON && Cuts::abseta < 2.37 && Cuts::pT > 20*GeV);
      declare(photons, "Photons");
      // Leading final state photons (Jet alg input)
      LeadingParticlesFinalState photonLeadfs(FinalState(Cuts::abseta < 5.0 && Cuts::pT >= 1.0*MeV));
      photonLeadfs.addParticleId(PID::PHOTON);
      declare(photonLeadfs, "LeadingPhoton");

      // Neutrinos
      IdentifiedFinalState nu_id;
      nu_id.acceptNeutrinos();
      PromptFinalState neutrinos(nu_id);
      neutrinos.acceptTauDecays(true); // false?
      declare(neutrinos, "Neutrinos");

      // Leptons
      PromptFinalState leptons(Cuts::abspid == PID::MUON || Cuts::abspid == PID::ELECTRON);         // input for leptons: muons and electrons, no taus
      leptons.acceptTauDecays(true);

      // Dress the leptons
      IdentifiedFinalState leptonfs(Cuts::abseta < 2.5 && Cuts::pT > 1*GeV);
      leptonfs.acceptIdPair(PID::ELECTRON && PID::MUON);
      declare(leptonfs, "Leptons");
      //Dressed leptons
      ///FinalState dressPhotons(Cuts::abspid == PID::PHOTON);
      ///DressedLeptons dressedLeptons(dressPhotons, leptons, 0.1, lepCuts);
      DressedLeptons dressedLeptons(photons, leptons, 0.1, lepCuts);                                // the momenta of nearby photons, within a deltaR = 0.1 cone, are added to the lepton before applying the selection
      declare(dressedLeptons, "DressedLeptons");
      //Full dressed leptons
      DressedLeptons fulldressedleptons(photons, leptons, 0.1, eta_full);

      // Jet alg input
      VetoedFinalState vfs(fs);
      vfs.addVetoOnThisFinalState(fulldressedleptons);
      vfs.addVetoOnThisFinalState(photonLeadfs);
      vfs.addVetoOnThisFinalState(neutrinos);

      // Particle-level jet clustering
      // All stable particles are considered in the clustering, except selected muons & the neutrinos originating from the top quarks
      FastJets jets(vfs, FastJets::ANTIKT, 0.4, JetAlg::Muons::ALL, JetAlg::Invisibles::DECAY);
      declare(jets, "Jets");

      std::cout<< " INITIALISE PROJECTIONS END " <<std::endl;


      // Book HISTOGRAMS (binning Buddha)

       //_totalWeights = 0.;                                                       // Event weight does not need to be included anymore. For compatibility, it's always == 1 now.

      if ( _mode == 1 or _mode == 3 ){ // Single lepton channel
        book(_h["sl_ph_pt"], "sl_ph_pt",{20,40,60,75,95,115,135,160,200,260,500});
        book(_h["sl_ph_pt_OF"], "sl_ph_pt_OF",{20,40,60,75,95,115,135,160,200,260,500});
        book(_h["sl_ph_abseta"], "sl_ph_abseta",{0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});

        book(_h["sl_ph_l_dR"], "sl_ph_l_dR",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["sl_ph_bjet_dR"], "sl_ph_bjet_dR",{0.4,0.8,1.3,1.9,2.6,3.4});
        book(_h["sl_l_jet_dR"], "sl_l_jet_dR",{0.4,0.8,1.3,1.9,2.6,3.4});

        book(_h["sl_leading_jet_pt"], "sl_leading_jet_pt",{25,80,140,200,300,450});

        book(_h["sl_MET"], "sl_MET",20, 0., 500.);                                 // more range
        book(_h["sl_HT"], "sl_HT",18, 0., 1800.);                                  // more range
        book(_h["sl_N_jet"], "sl_N_jet",10, 2.5, 12.5);                            // match bins
        book(_h["sl_N_leptons"], "sl_N_leptons",5, -0.5, 4.5);
        //book(_h["sl_N_el"], "sl_N_el",5, -0.5, 4.5);                               // match bins
        //book(_h["sl_N_mu"], "sl_N_mu",5, -0.5, 4.5);                               // match bins
        book(_h["sl_N_ph"], "sl_N_ph",10, -0.5, 9.5);                              // match bins
        book(_h["sl_N_bjet"], "sl_N_bjet",8, -0.5, 7.5);                           // match bins

        book(_fidWeights,"_fidWeights");

/*
        book(_h["sldl_ph_pt"], "sldl_ph_pt",{20,40,60,75,95,115,135,160,200,260,500});              // sl + dl combined
        book(_h["sldl_ph_abseta"], "sldl_ph_abseta",{0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});
*/
      }


      if ( _mode == 2 or _mode == 3 ){ // Dilepton channel
        book(_h["dl_ph_pt"], "dl_ph_pt",{20, 35, 50, 70, 130, 200, 500});
        book(_h["dl_ph_pt_OF"], "dl_ph_pt_OF",{20, 35, 50, 70, 130, 200, 500});
        book(_h["dl_ph_abseta"], "dl_ph_abseta",{0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});

        book(_h["dl_ph_l_dR"], "dl_ph_l_dR",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["dl_ph_bjet_dR"], "dl_ph_bjet_dR",{0.4,0.8,1.3,1.9,2.6,3.4});
        book(_h["dl_l_jet_dR"], "dl_l_jet_dR",{0.4,0.8,1.3,1.9,2.6,3.4});

        book(_h["dl_leading_jet_pt"], "dl_leading_jet_pt",{25,80,140,200,300,450});

        book(_h["dl_ph_l1_dR"], "dl_ph_l1_dR",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["dl_ph_l1_dR_OF"], "dl_ph_l1_dR_OF",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["dl_ph_l2_dR"], "dl_ph_l2_dR",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["dl_ph_l2_dR_OF"], "dl_ph_l2_dR_OF",{0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        book(_h["dl_ll_dEta"], "dl_ll_dEta",{0.0,0.5,1.0,1.5,2.0,2.5,3.0,4.5});
        book(_h["dl_ll_dPhi"], "dl_ll_dPhi",{0.0,0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.2});
        book(_h["dl_ll_pt"], "dl_ll_pt",{0,30,60,90,130,210,420});
        book(_h["dl_ll_pt_OF"], "dl_ll_pt_OF",{0,30,60,90,130,210,420});

        book(_h["dl_MET"], "dl_MET",20, 0., 500.);                                 // more range
        book(_h["dl_HT"], "dl_HT",18, 0., 1800.);                                  // more range
        book(_h["dl_N_jet"], "dl_N_jet",10, 2.5, 12.5);                            // match bins
        book(_h["dl_N_leptons"], "dl_N_leptons",5, -0.5, 4.5);
        //book(_h["dl_N_el"], "dl_N_el",5, -0.5, 4.5);                               // match bins
        //book(_h["dl_N_mu"], "dl_N_mu",5, -0.5, 4.5);                               // match bins
        book(_h["dl_N_ph"], "dl_N_ph",10, -0.5, 9.5);                              // match bins
        book(_h["dl_N_bjet"], "dl_N_bjet",8, -0.5, 7.5);                           // match bins

        book(_fidWeights,"_fidWeights");


/*
        book(_h["sldl_ph_pt"], "sldl_ph_pt",{20,40,60,75,95,115,135,160,200,260,500});              // sl + dl combined
        book(_h["sldl_ph_abseta"], "sldl_ph_abseta",{0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});
*/
      }

      std::cout<< " BOOKING HISTOGRAMS END " <<std::endl;

    }   //init() ends



    /// Perform the per-event analysis-----------------------------------------------------------------------------------------
    // select particles, filter according to cuts, loop over combinations, construct observables, fill histograms
    void analyze(const Event& event) {

      //_totalWeights += event.weight();

      FourMomentum p_miss(0.,0.,0.,0.);
      FourMomentum lepton(0.,0.,0.,0.);

      _met = 0.;
      _HT = 0.;
      _nlepton = 0;
      //_nelectron = 0;
      //_nmuon = 0;
      _nphoton = 0;
      _njet = 0;
      _nbjet = 0;

      std::cout<<"\n\nStarting New Event"<<std::endl;
      std::cout<<"--------------Event [[" << event.genEvent()->event_number() <<"]] ----------------------"<<std::endl;

      //std::cout<<"Event weight "<<event.weight()<<std::endl;
      //std::cout<<"total Event weight "<<_totalWeights<<std::endl;

      /// Fetch objects, using the projections
      // Get photons
      Particles photons                     = apply<PromptFinalState>(event, "Photons").particlesByPt();
      // Get neutrinos
      Particles neutrinos                   = apply<PromptFinalState>(event, "Neutrinos").particlesByPt();
      // Get leptons
      vector<DressedLepton> leptons         = apply<DressedLeptons>(event, "DressedLeptons").dressedLeptons();
      // Get charged particles for signal photon isolation
      ChargedFinalState charged             = apply<ChargedFinalState>(event, "CFS");
      // Get jets
      Jets jets                             = apply<JetAlg>(event, "Jets").jetsByPt(Cuts::abseta < 2.5 && Cuts::pT > 25*GeV);

      std::cout <<  "Output jets : "<< jets << std::endl;
      std::cout <<  "Output leptons : "<< leptons << std::endl;

      /// Filter according to cuts
      // Photon isolation
      //if ( photons.size() != 1 ) vetoEvent;
      if ( photons.size() < 1 ) vetoEvent;

      vector<const Particle*> iso_photons;
      for (const Particle& ph : photons) {
           double conePt = 0.0;
           Particles photSurround = charged.particles(deltaRLess(ph, 0.2));
              for (const Particle& p : photSurround) {
              conePt += p.pt();
              }
           if ( conePt / ph.pT() < 0.05 ) {
            iso_photons.push_back(&ph);
            ifilter_discard(jets, deltaRLess(ph, 0.4) );           // Overlap removal photons and jets: Remove (discard) jets with dR < 0.4 from any of the isolated photon candidates
           }

      }


      if (iso_photons.size() != 1 ) vetoEvent;
//      {
//      std::cout<<"--------------------------------Isolated photon vetoed event ----------------------------"<<std::endl;
//      }


//      if (iso_photons.size() < 1 ) vetoEvent;
//      {
//      std::cout<<"--------------------------------Isolated photon vetoed event ----------------------------"<<std::endl;
//        }



      // Photons and jets: Remove (discard) jets with dR < 0.4 from any of the isolated photon candidates
      // --> see photon isolation


      // Jets and leptons: Remove (discard) leptons with dR < 0.4 from any of the jets
      for (Jet j : jets) ifilter_discard(leptons, deltaRLess(j, 0.4));


      // Missing ET
      for(const Particle& p : neutrinos) p_miss+=p.momentum();
       _met = p_miss.Et()/GeV;


      // b-tagging
      Jets bjets;
      for(const Jet jet : jets) {
       if (jet.bTagged(Cuts::pT > 5*GeV)) bjets += jet;
      }
      if ( bjets.size() == 0 ) vetoEvent;


      // Object counters
      _nlepton = leptons.size();
      //_nelectron = electrons.size();
      //_nmuon = muons.size();
      _nphoton = iso_photons.size();
      _njet = jets.size();
      _nbjet = bjets.size();

      //NEW: Size lepton vector BEFORE filling condition
      std::cout <<  "Number of leptons is (before filling condition) : "<< _nlepton << std::endl;
      //NEW: Size jet vector BEFORE filling condition
      std::cout <<  "Number of jets  is (before filling condition) : "<< _njet << std::endl;
      //NEW: Size bjet vector BEFORE filling condition
      std::cout <<  "Number of bjets is (before filling condition) : "<< _nbjet << std::endl;


      const Particle& photon = (*iso_photons[0]);

      // Veto event if photon too close to a lepton                                                 //new with Carmen
      for (const DressedLepton& lep : leptons) {
        if ( deltaR(lep, photon) < 0.4 ) vetoEvent;
      }


      // Calculate H_T                                                                              // HT = pT_photon + pT_lepton + MET + pT_jets + pT_bjets
      _HT = photon.pT() + lepton.pT() + _met;
      std::cout <<  "HT (y,l,met) : "<< _HT << std::endl;
      for (int k=0; k < _njet; ++k) {_HT += jets[k].pT();}
      std::cout <<  "HT (y,l,met,pTjets) : "<< _HT << std::endl;
      for (int k=0; k < _nbjet; ++k) {_HT += bjets[k].pT();}
      std::cout <<  "HT (y,l,met,pTjets,pTbjets) : "<< _HT << std::endl;


      /// Filling HISTOGRAMS
      std::cout<<"--------------------------------Start filling histograms----------------------------"<<std::endl;

      // Fill histos in single lepton channel
      if ( _mode == 1 || _mode == 3 ) {
        //if ( jets.size() >= 4  && leptons.size() == 1 ) {
        if ( jets.size() >= 4 && bjets.size() >= 1  && leptons.size() == 1 ) {                      // SL: exactly one photon, exactly one lepton (muon or electron), at least four jets, at least one bjet
           // dRmin(photon,lepton)                                                                   ///*
          double sl_deltaRGhost_ph_l;
          double sl_deltaRMin_ph_l = 999.0;
          for (const DressedLepton& lep : leptons) {
            sl_deltaRGhost_ph_l = deltaR(photon, lep);
            if ( sl_deltaRGhost_ph_l <  sl_deltaRMin_ph_l ) sl_deltaRMin_ph_l = sl_deltaRGhost_ph_l;
          }
          if (sl_deltaRMin_ph_l >= max_Rmin) sl_deltaRMin_ph_l = max_Rmin - 0.4;
          // dRmin(photon,bjet)                                                                    // sl: nur ein Photon, hier ist der naechstgelegene bjet zu waehlen
           double sl_deltaRGhost_ph_bjet;
           double sl_deltaRMin_ph_bjet = 999.0;
           Jet bjet;
           for (const Jet bjet : bjets) {
             sl_deltaRGhost_ph_bjet = deltaR(bjet, photon);
             if ( sl_deltaRGhost_ph_bjet < sl_deltaRMin_ph_bjet ) sl_deltaRMin_ph_bjet = sl_deltaRGhost_ph_bjet;
           }
           if (sl_deltaRMin_ph_bjet >= max_Rmin) sl_deltaRMin_ph_bjet = max_Rmin - 0.4;
          //dRmin(lepton,jet)                                                                      // sl: nur ein Lepton (sl, egal ob e oder mu (s. paper)), hier ist der naechstgelegene jet zu waehlen
           double sl_deltaRGhost_l_jet;
           double sl_deltaRMin_l_jet = 999.0;
           for (const DressedLepton& lep : leptons) {
             for (const Jet jet : jets) {
             sl_deltaRGhost_l_jet = deltaR(lep, jet);
             if ( sl_deltaRGhost_l_jet < sl_deltaRMin_l_jet ) {sl_deltaRMin_l_jet = sl_deltaRGhost_l_jet;
              }
             }
           }
           if (sl_deltaRMin_l_jet >= max_Rmin) sl_deltaRMin_l_jet = max_Rmin - 0.4;

          // calculate photon pT with included overflow
          double sl_ph_pt_OF = photon.pT();
          if (sl_ph_pt_OF >= max_pt_ph) sl_ph_pt_OF = max_pt_ph - 50;

          // calculate leading jet pT with included overflow
          double sl_leading_jet_pt = jets[0].pT();
          if (sl_leading_jet_pt >= max_pt) sl_leading_jet_pt = max_pt - 45;


          _h["sl_ph_pt"]->fill(   photon.pT()/GeV );
          _h["sl_ph_pt_OF"]->fill(   sl_ph_pt_OF/GeV );
          _h["sl_ph_abseta"]->fill(  photon.abseta() );

/*           _h["sldl_ph_pt"]->fill(   photon.pT()/GeV );*/                                       // sl + dl combined

          //_h["sl_ph_l_dR"]->fill( deltaR(photon, leptons[0]) );                                   // sl: nur ein photon und lepton, daher naechstgelegener Abstand garantiert.
          _h["sl_ph_l_dR"]->fill( sl_deltaRMin_ph_l);
          //_h["sl_ph_jet_dR"]->fill( deltaR(photon, jets[0]) );                                  // jets[0]=clostest bjet?
          _h["sl_ph_bjet_dR"]->fill( sl_deltaRMin_ph_bjet );
          _h["sl_l_jet_dR"]->fill( sl_deltaRMin_l_jet );
          //_h["sl_l_jet_dR"]->fill(deltaR(jets[0],leptons[0]));
          //_h["sl_l_jet_dR"]->fill( deltaR(leptons[0],jets[0]) );                                // btw any selected leptons and jets
          //_h["sl_l_jet_dR"]->fill( deltaR(leptons[0],jets[1]) );                                // btw any selected leptons and jets
          ///_h["sl_leading_jet_pt"]->fill(jets[0].pT()/GeV);                                        // leading jet
          _h["sl_leading_jet_pt"]->fill(sl_leading_jet_pt/GeV);                                // leading jet with OF

          _h["sl_MET"]->fill(_met);
          _h["sl_HT"]->fill(_HT);
          _h["sl_N_jet"]->fill(_njet);
          _h["sl_N_leptons"]->fill(_nlepton);
          //_h["sl_N_el"]->fill(_nelectron);
          //_h["sl_N_mu"]->fill(_nmuon);
          _h["sl_N_ph"]->fill(_nphoton);
          _h["sl_N_bjet"]->fill(_nbjet);

          _fidWeights->fill();

        std::cout<<"The SL fiducial weight is : "<< ( _fidWeights->val())<<std::endl;

        //NEW: Size object vector AFTER filling condition
        std::cout <<  "Number of leptons is (after SL filling condition) : "<< _nlepton << std::endl;
        std::cout <<  "Number of jets is (after SL filling condition) : "<< _njet << std::endl;
        std::cout <<  "Number of bjets is (after SL filling condition) : "<< _nbjet << std::endl;

        std::cout<<"Single lepton event "<<eventNum<<" so updated "<<std::endl;
        std::cout<<"---------------------------------DONE with single lepton event-----------------------------"<<std::endl;
        eventNum++;
        }
      }



      // Fill histos in dilepton channel
      if ( _mode == 2 || _mode == 3 ) {
        if ( jets.size() >= 2 && bjets.size() >= 1 && leptons.size() == 2 ) {                      // DL: exactly one photon, exactly two leptons (combinations of muon, electron), at least two jets, at least one bjet
           // dRmin(photon, lepton)                                                                // dl: nur ein photon, hier ist der geringste Abstand zu einem lepton zu waehlen
           double dl_deltaRGhost_ph_l;
           double dl_deltaRMin_ph_l = 999.0;
           for (const DressedLepton& lep : leptons) {
             dl_deltaRGhost_ph_l = deltaR(lep, photon);
             if ( dl_deltaRGhost_ph_l < dl_deltaRMin_ph_l ) dl_deltaRMin_ph_l = dl_deltaRGhost_ph_l;
           }
           if (dl_deltaRMin_ph_l >= max_Rmin) dl_deltaRMin_ph_l = max_Rmin - 0.4;
           // dRmin(photon,bjet)
           double dl_deltaRGhost_ph_bjet;
           double dl_deltaRMin_ph_bjet = 999.0;
           Jet bjet;
           for (const Jet bjet : bjets) {
             dl_deltaRGhost_ph_bjet = deltaR(bjet, photon);
             if ( dl_deltaRGhost_ph_bjet < dl_deltaRMin_ph_bjet ) dl_deltaRMin_ph_bjet = dl_deltaRGhost_ph_bjet;
           }
           if (dl_deltaRMin_ph_bjet >= max_Rmin) dl_deltaRMin_ph_bjet = max_Rmin - 0.4;
          //dRmin(lepton,jet) (runs, check results)
          double dl_deltaRGhost_l_jet;
          double dl_deltaRMin_l_jet = 999.0;
          //Jet jet;
          for (const DressedLepton& lep :leptons) {
            //for (unsigned int jet = 0; jet < jets.size(); jet++) {
            for (const Jet jet : jets) {
             dl_deltaRGhost_l_jet = deltaR(lep, jet);
             if ( dl_deltaRGhost_l_jet < dl_deltaRMin_l_jet ) {dl_deltaRMin_l_jet = dl_deltaRGhost_l_jet;
             //NEW: Output deltaRMin
             std::cout <<  "dl_deltaRMin_l_jet is (after DL filling condition) : "<< dl_deltaRMin_l_jet << std::endl;
             }
            }
          }
          if (dl_deltaRMin_l_jet >= max_Rmin) dl_deltaRMin_l_jet = max_Rmin - 0.4;

          // calculate photon pT with included overflow
          double dl_ph_pt_OF = photon.pT();
          if (dl_ph_pt_OF >= max_pt_ph) dl_ph_pt_OF = max_pt_ph - 50;

          // calculate leading jet pT with included overflow
          double dl_leading_jet_pt = jets[0].pT();
          if (dl_leading_jet_pt >= max_pt) dl_leading_jet_pt = max_pt - 45;

          // calculate dR(y,l1) with included overflow
          double dl_deltaR_y_l1 = deltaR(photon, leptons[0]);
          if (dl_deltaR_y_l1 >= max_Rmin) dl_deltaR_y_l1 = max_Rmin - 0.4;

          // calculate dR(y,l2) with included overflow
          double dl_deltaR_y_l2 = deltaR(photon, leptons[1]);
          if (dl_deltaR_y_l2 >= max_Rmin) dl_deltaR_y_l2 = max_Rmin - 0.4;

          // calculate pt of dilepton system dl_ll_pt
          FourMomentum ll = leptons[0].mom() + leptons[1].mom();

          // calculate pT of dilepton system with included overflow
          double dl_ll_pt_OF = ll.pT();
          if (dl_ll_pt_OF >= max_pt_ll) dl_ll_pt_OF = max_pt_ll - 42;


      //const DressedLepton& lep0 = (*leptons[0]);
      //const DressedLepton& lep1 = (*leptons[1]);

//-----------------------------------------------------*/

          _h["dl_ph_pt"]->fill( photon.pT()/GeV );
          _h["dl_ph_pt_OF"]->fill( dl_ph_pt_OF/GeV );

/*           _h["sldl_ph_pt"]->fill(   photon.pT()/GeV );*/                                           // sl + dl combined

          _h["dl_ph_abseta"]->fill( photon.abseta() );
          _h["dl_ph_l_dR"]->fill( dl_deltaRMin_ph_l );
          _h["dl_ph_bjet_dR"]->fill( dl_deltaRMin_ph_bjet );
          _h["dl_l_jet_dR"]->fill(dl_deltaRMin_l_jet);
          ///_h["dl_leading_jet_pt"]->fill(jets[0].pT()/GeV);                                            // leading jet
          _h["dl_leading_jet_pt"]->fill(dl_leading_jet_pt/GeV);                                    // leading jet with OF
          _h["dl_ph_l1_dR"]->fill( deltaR(photon, leptons[0]) );                                      // dR(ph,l1)
          _h["dl_ph_l1_dR_OF"]->fill( dl_deltaR_y_l1 );                                               // dR(ph,l1) with OF
          _h["dl_ph_l2_dR"]->fill( deltaR(photon, leptons[1]) );                                      // dR(ph,l2)
          _h["dl_ph_l2_dR_OF"]->fill( dl_deltaR_y_l2 );                                               // dR(ph,l2) with OF
          _h["dl_ll_dEta"]->fill( deltaEta(leptons[0], leptons[1]) );
          _h["dl_ll_dPhi"]->fill( deltaPhi(leptons[0], leptons[1]) );
          //_h["dl_ll_pt"]->fill((leptons[0].pT()+leptons[1].pT())/GeV);                              // shifted distribution
          _h["dl_ll_pt"]->fill(ll.pT()/GeV);                                                          // pT dilepton system
          _h["dl_ll_pt_OF"]->fill(dl_ll_pt_OF/GeV);
          ///_h["dl_ll_m"]->fill(ll.mass());

          _h["dl_MET"]->fill(_met);
          _h["dl_HT"]->fill(_HT);
          _h["dl_N_jet"]->fill(_njet);
          _h["dl_N_leptons"]->fill(_nlepton);
          //_h["dl_N_el"]->fill(_nelectron);
          //_h["dl_N_mu"]->fill(_nmuon);
          _h["dl_N_ph"]->fill(_nphoton);
          _h["dl_N_bjet"]->fill(_nbjet);

          _fidWeights->fill();

        std::cout<<"The DL fiducial weight is : "<< ( _fidWeights->val())<<std::endl;

        //NEW: Size object vector AFTER filling condition
        std::cout <<  "Number of leptons is (after DL filling condition) : "<< _nlepton << std::endl;
        std::cout <<  "Number of jets is (after DL filling condition) : "<< _njet << std::endl;
        std::cout <<  "Number of bjets is (after DL filling condition) : "<< _nbjet << std::endl;

        std::cout<<"Dilepton event "<<eventNum<<" so updated "<<std::endl;
        std::cout<<"---------------------------------DONE with dilepton event-----------------------------"<<std::endl;
        eventNum++;
        }
      }



    } // analyze() ends



    /// Normalise HISTOGRAMS after the run, OUTPUT-----------------------------------------------------------------------------
    void finalize() {

      const double eff = (_fidWeights->val())/sumOfWeights();
      const double err = sqrt(eff*(1-eff)/numEvents());

      //INFO: How to use cross section in a Rivet routine, i.e. crossSection() (not crossSections())
      //ATTENTION Athena expects cross-sections in pb, so if the user is scaling the histograms using the "/femtobarn" in the routine, it assumes that the value coming out of "crossSections()" is in pb.

/*    double 	crossSection () const               //Get the process cross-section in pb. Throws if this hasn't been set.
      double    crossSections () const              //The generation cross-sections associated with the event.
      double 	sumOfWeights () const               //Alias double 	sumW () const : Get the sum of event weights seen (via the analysis handler).
      double 	weights () const                    //The generation weights associated with the event.
      double 	weight () const                     //Obsolete weight method. Always returns 1 now.
*/

      // Compute fiducial cross-section in fb
      const double fidCrossSection = eff * crossSection()/femtobarn;
      const double fidCrossSecError = err * crossSection()/femtobarn;
      std::cout<<":::::::::::::::::::::FINALIZE:::::::::::::::::::::::::"<<std::endl;
      // Print out result
      MSG_INFO("==================================================");
      //MSG_INFO("==== Total cross-section: " << 1.*crossSection()/femtobarn<< " fb");          // fb or pb? see definition right above (ATTENTION) (used in Run1, Run2)
      MSG_INFO("==== Total cross-section: " << 1.*crossSection()/femtobarn<< " fb");       // rivet.CrossSection = 1.5738428 (for SEPERATE RUN of SL or DL: atlasMC sample (2.84 pb) * Genfilteff of 0.55417
      MSG_INFO("==== Fiducial cross-section: " << fidCrossSection << " fb");
      MSG_INFO("==== selected weighted events: " <<  _fidWeights->val() << ", total weighted events: " << sumOfWeights());
      MSG_INFO("==================================================");
      MSG_INFO("==== Selection efficiency: " << eff << " +/- " << err << " (statistical error)");
      MSG_INFO("==================================================");
      MSG_INFO("==== Fiducial cross-section Error : " << fidCrossSecError << " fb");
      MSG_INFO("==================================================");

      // Normalise histograms after the run
      const double normto(crossSection() / femtobarn / sumOfWeights());
      for (auto &hist : _h) {
        //normalize(hist.second, 1.0, true);                                  //normalize (const Histo1DPtr(&histos)[array_size], CounterAdapter norm=1.0, bool includeoverflows=true)
        scale(hist.second, normto);
       }

    } // finalize() ends

  /// @name Histograms
  private:

    int _mode;
    int eventNum = 0;
    CounterPtr _fidWeights;
    //double _totalWeights;
    double _met;
    double _HT;
    double _nlepton;
    //double _nelectron;
    //double _nmuon;
    double _nphoton;
    double _njet;
    double _nbjet;

    //Overflow bins
    double max_Rmin = 3.4;
    double max_pt = 450;
    double max_pt_ll = 420;
    double max_pt_ph = 500;

    map<string, Histo1DPtr> _h;

  }; /// Analysis class end

  // The hook for the plugin system
  DECLARE_RIVET_PLUGIN(tty_NLO_diffcross_ATLAS_TEST);

}
