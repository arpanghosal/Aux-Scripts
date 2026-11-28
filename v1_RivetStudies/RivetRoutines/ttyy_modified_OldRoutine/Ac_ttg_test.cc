// -*- C++ -*-
#include "Rivet/Analysis.hh"
#include "Rivet/Projections/FinalState.hh"
#include "Rivet/Projections/FastJets.hh"
#include "Rivet/Projections/ChargedFinalState.hh"
#include "Rivet/Projections/LeadingParticlesFinalState.hh"
#include "Rivet/Projections/VetoedFinalState.hh"
#include "Rivet/Projections/IdentifiedFinalState.hh"
//#include "Rivet/Projections/InvisibleFinalState.hh"
#include "Rivet/Projections/DressedLeptons.hh"
#include "Rivet/Projections/UnstableFinalState.hh"
#include "Rivet/Projections/PartonicTops.hh"
#include "Rivet/Projections/PromptFinalState.hh"
#include "stdio.h"
namespace Rivet {


  /// @brief Add a short analysis description here
  class Ac_ttg_test : public Analysis {
  public:

    /// Constructor
    DEFAULT_RIVET_ANALYSIS_CTOR(Ac_ttg_test);

    /// Book histograms and initialise projections before the run
    void init() {

      Cut eta_full = Cuts::abseta < 5.0; // && Cuts::pT >= 100.*MeV;
      Cut eta_lep  = Cuts::abseta < 2.5;
      Cut lepCuts  = Cuts::abseta < 2.5 && Cuts::pT > 25.0*GeV;
      Cut lepCutsVeto = Cuts::abseta < 2.5 && Cuts::pT > 7.0*GeV;

      // Initialise and register projections
//      declare(FinalState(eta_full), "FS");
      

      // * Charged particles for signal photon isolation
      declare(ChargedFinalState(), "CFS");



       // Parton level top quarks
      PartonicTops partonTops;
      declare(partonTops, "PartonTops");

      ///Get photons
      PromptFinalState photonfs(Cuts::abspid == PID::PHOTON && Cuts::abseta < 2.5 && Cuts::pT > 15*GeV);
      declare(photonfs, "photons");
      LeadingParticlesFinalState photonLeadfs(FinalState(-5.0, 5.0, 1.0*MeV));
      photonLeadfs.addParticleId(PID::PHOTON);
      declare(photonLeadfs, "LeadingPhoton");



      // * Invisibles -> included in neutrinos below
      //InvisibleFinalState prompt_invis(true, true); // require promptness & allow from prompt tau decays



      // Projection to find neutrinos and produce MET
      IdentifiedFinalState nu_id;
      nu_id.acceptNeutrinos();
      PromptFinalState neutrinos(nu_id);
      neutrinos.acceptTauDecays(true);
      declare(neutrinos, "neutrinos");

      //Get electrons
      IdentifiedFinalState electronfs(Cuts::abseta < 2.5 && Cuts::pT > 1*GeV);
      electronfs.acceptIdPair(PID::ELECTRON);
      declare(electronfs, "electrons");
      DressedLeptons dressedelectrons(photonfs, electronfs, 0.1, lepCuts); //*
      declare(dressedelectrons, "dressedelectrons");
      DressedLeptons fulldressedelectrons(photonfs, electronfs, 0.1, eta_full);

      //Get muons
      IdentifiedFinalState muonfs(Cuts::abseta < 2.5 && Cuts::pT > 1*GeV);
      muonfs.acceptIdPair(PID::MUON);
      declare(muonfs, "muons");
      DressedLeptons dressedmuons(photonfs, muonfs, 0.1, lepCuts);
      declare(dressedmuons, "dressedmuons");
      DressedLeptons fulldressedmuons(photonfs, muonfs, 0.1, eta_full);

      // * Add new lepton collection for veto of 2nd lepton pt > 7 GeV
      FinalState dressPhotons(Cuts::abspid == PID::PHOTON);
      DressedLeptons vetodressedElectrons(dressPhotons, electronfs, 0.1, lepCutsVeto);
      declare(vetodressedElectrons, "VetoDressedElectrons");
      DressedLeptons vetodressedMuons(dressPhotons, muonfs, 0.1, lepCutsVeto);
      declare(vetodressedMuons, "VetoDressedMuons");

      // Jet clustering
      VetoedFinalState vfs;
      vfs.addVetoOnThisFinalState(fulldressedelectrons);
      vfs.addVetoOnThisFinalState(fulldressedmuons);
      vfs.addVetoOnThisFinalState(neutrinos);
      vfs.addVetoOnThisFinalState(photonLeadfs);
      FastJets jets(vfs, FastJets::ANTIKT, 0.4, JetAlg::ALL_MUONS, JetAlg::ALL_INVISIBLES);
      declare(jets, "jets");

      // Book histograms
      _fidWeights = 0.;
      _totalWeights = 0.;

      _h["photon_pT0"] = bookHisto1D("photon_pT0", {25,50,75,100,125,150,175,200,225,250,275,300});
      _h["photon_pT1"] = bookHisto1D("photon_pT1", {25,50,75,100,125,150,175,200,225,250,275,300});
      _h["photon_abseta0"] = bookHisto1D("photon_abseta0", {-0.2,0,0.2,0.4,0.6,0.8,1.0,1.2,1.37,1.52,1.8,2.0,2.37,2.5,3.0});
      _h["photon_abseta1"] = bookHisto1D("photon_abseta1", {-0.2,0,0.2,0.4,0.6,0.8,1.0,1.2,1.37,1.52,1.8,2.0,2.37,2.5,3.0});
      _h["lepton_pT"] = bookHisto1D("lepton_pT", {0,25,50,75,100,125,150,175,200,225,250,275,300});
      _h["lepton_abseta"] = bookHisto1D("lepton_abseta", {-0.2,0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.37,2.5,3.0});
      _h["leading_jet_pT"] = bookHisto1D("leading_jet_pT", 22, 25, 575.);
      _h["leading_jet_abseta"] = bookHisto1D("leading_jet_abseta", {-0.2,0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.37,2.5,3.0});
      _h["subleading_jet_pT"] = bookHisto1D("subleading_jet_pT", 17, 25, 425);
      _h["subleading_jet_abseta"] = bookHisto1D("subleading_jet_abseta", {-0.2,0,0.2,0.4,0.6,0.8,1.0,1.2,1.4,1.6,1.8,2.0,2.37,2.5,3.0});


      _h["dR_ph0lep"] = bookHisto1D("dR_ph0lep", {0,0.4,0.8,1.2,1.6,2.0,2.4,3.0,3.5});
      _h["dR_ph1lep"] = bookHisto1D("dR_ph1lep", {0,0.4,0.8,1.2,1.6,2.0,2.4,3.0,3.5});
      _h["dR_lepjet"] = bookHisto1D("dR_lepjet", {0.,0.4,0.8,1.2,1.6,2.0,2.4,2.6,3.0,3.5});
      _h["dR_ph0jet"] = bookHisto1D("dR_ph0jet", {0.,0.4,0.8,1.2,1.6,2.0,2.4,3.0,3.5});
      _h["dR_ph1jet"] = bookHisto1D("dR_ph1jet", {0.,0.4,0.8,1.2,1.6,2.0,2.4,3.0,3.5});
      _h["dR_ph0ph1"] = bookHisto1D("dR_ph0ph1", {0.,0.4,0.8,1.2,1.6,2.0,2.4,3.0,3.5});

      _h["mtt"] = bookHisto1D("mtt", 17, 0., 1400.);
      _h["pTtt"] = bookHisto1D("pTtt", 16, -20., 300.);
      _h["mttgg"] = bookHisto1D("mttgg", 16, 200., 1800.);
      _h["pTttgg"] = bookHisto1D("pTttgg", 17, -20., 800.);
      _h["offtop_b4"] = bookHisto1D("offtop_b4", 2, 0, 2);

      _h["MET"] = bookHisto1D("MET", 8, 0., 400.);
      _h["N_jet"] = bookHisto1D("N_jet", 10, 3, 13);
      _h["N_el"] = bookHisto1D("N_el", 5, -1, 4);
      _h["N_mu"] = bookHisto1D("N_mu", 5, -1, 4);
      _h["N_ph"] = bookHisto1D("N_ph", 10, 0, 10);
      _h["N_bjet"] = bookHisto1D("N_bjet", 6, 0, 6);

    }   // init ends here


    /// Perform the per-event analysis
    void analyze(const Event& e) {

      _totalWeights += e.weight();
      
      FourMomentum p_miss(0.,0.,0.,0.);
      FourMomentum top(0.,0.,0.,0.);
      FourMomentum tbar(0.,0.,0.,0.);
      FourMomentum tt(0.,0.,0.,0.);
      FourMomentum ttgg(0.,0.,0.,0.);
      FourMomentum lepton(0.,0.,0.,0.);

      _mtt = 0.;
      _pTtt = -20.;
      _mttgg = -20.;
      _pTttgg = -20.;
      _met = 0.;
     _dR_ph0lep = 0.;
     _dR_ph1lep = 0.;
        _dR_ph0ph1 = 0.;
      _nelectron = 0;
      _nmuon = 0;
      _nphoton = 0;
      _njet = 0;
      _nbjet = 0;
      std::cout<<"\n\n---------------------- Starting New Event-------------------\n"<<std::endl; 
      std::cout<<"--------------Event [[" << e.genEvent()->event_number() <<"]] ----------------------"<<std::endl;
      std::cout<<"Event weight "<<e.weight()<<std::endl;
      std::cout<<"total Event weight "<<_totalWeights<<std::endl;

      // Get partonic tops and calculate mtt
      const Particles partontops = applyProjection<PartonicTops>(e, "PartonTops").particlesByPt();
      bool foundT = false, foundTBar = false;
      for (const Particle& ptop : partontops) {
          const int pid = ptop.pid();
          if (pid == PID::TQUARK) {
            top = ptop.momentum();
            foundT = true;
          } else if (pid == -PID::TQUARK) {
            tbar = ptop.momentum();
            foundTBar = true;
          }
      }
      //If we get top and antitop in the event, then do this to get all details for the ttbar  : 
      if(foundT && foundTBar){
      tt = top+tbar;
      _mtt = tt.mass()/GeV;
      _pTtt = tt.pT()/GeV;
      }
       

 
      // Get the selected objects, using the projections
      // Get photons
      Particles photons = applyProjection<PromptFinalState>(e, "photons").particlesByPt();
      // Get neutrinos
      Particles neutrinos = applyProjection<PromptFinalState>(e, "neutrinos").particlesByPt();
      // Get leptons
      vector<DressedLepton> electrons = applyProjection<DressedLeptons>(e, "dressedelectrons").dressedLeptons();
      vector<DressedLepton> vetoelectrons     = applyProjection<DressedLeptons>(e, "VetoDressedElectrons").dressedLeptons();
      Particles bare_el  = apply<IdentifiedFinalState>(e, "electrons").particles();
      vector<DressedLepton> muons = applyProjection<DressedLeptons>(e, "dressedmuons").dressedLeptons();
      vector<DressedLepton> vetomuons     = applyProjection<DressedLeptons>(e, "VetoDressedMuons").dressedLeptons();
      Particles bare_mu  = apply<IdentifiedFinalState>(e, "muons").particles();
      // Get jets
      Jets jets = apply<JetAlg>(e, "jets").jetsByPt(Cuts::abseta < 2.5 && Cuts::pT > 25*GeV);

      // Remove photons close to leptons
      for (const Particle& el : bare_el) ifilter_discard(photons, deltaRLess(el, 0.4));
      for (const Particle& mu : bare_mu) ifilter_discard(photons, deltaRLess(mu, 0.4));
      // Remove jets close to leptons and photons
      for (const DressedLepton& el : electrons) ifilter_discard(jets, deltaRLess(el, 0.2));
      for (const DressedLepton& mu : muons) ifilter_discard(jets, deltaRLess(mu, 0.2));
      //for (const Particle& ph : photons) ifilter_discard(jets, deltaRLess(ph, 0.4));
      // *

      // discard photons close to jets
      Particles iso_photons;
      const ChargedFinalState& chargedFS = applyProjection<ChargedFinalState>(e, "CFS");
      for (const Particle& ph : photons) {
        const double conePt = sum(chargedFS.particles(deltaRLess(ph, 0.2)), Kin::pT, 0.0);
        if (conePt/ph.pT() < 0.05) {
          iso_photons += ph;
          ifilter_discard(jets, deltaRLess(ph, 0.4));
        }
      }


      // * Veto on events without two good photons
      if (iso_photons.size() < 2) vetoEvent;
      if (iso_photons[0].pT() <= 20*GeV || iso_photons[0].abseta() >= 2.37) vetoEvent;
      if (iso_photons[1].pT() <= 20*GeV || iso_photons[1].abseta() >= 2.37) vetoEvent;

      // Remove leptons close to jets
      for (Jet j : jets) ifilter_discard(electrons, deltaRLess(j, 0.4));
      for (Jet j : jets) ifilter_discard(muons, deltaRLess(j, 0.4));

      // Missing ET 
      foreach(const Particle& p, neutrinos) p_miss+=p.momentum();
      _met = p_miss.Et()/GeV;

      // b-tagging
      Jets bjets;
      foreach(const Jet jet, jets) {
       if (jet.bTagged(Cuts::pT > 5*GeV)) bjets += jet; // *
      }
      if (bjets.empty()) vetoEvent;
      Jet lbjet; Jet hbjet;


       std::cout<< "\n <<Photon vector>> "<<photons<<std::endl;
      // Objets counters
      _nelectron = electrons.size();
      std::cout <<  "Size of el vector is  : "<< _nelectron << std::endl;
      _nmuon = muons.size();
      std::cout <<  "Size of mu vector is  : "<< _nmuon << std::endl;
      _nphoton = iso_photons.size();  // * 
      std::cout <<  "Size of photon vector is  : "<< _nphoton << std::endl;
      _njet = jets.size();
      std::cout <<  "Size of Jet vector is  : "<< _njet << std::endl;
      _nbjet = bjets.size();
      std::cout <<  "Size of B-Jet vector is  : "<< _nbjet << std::endl;

      if ( _nelectron > 1 || _nmuon > 1 ) vetoEvent;

     if (_nphoton < 2 || _njet < 4 || vetoelectrons.size() > 1 || vetomuons.size() > 1)
      {
       std::cout<<"*** !!!Event " <<eventNum <<" vetoed for object numbers ***!!!"<<std::endl;
       vetoEvent; }  //Veto any events with less than 2 photons

       std::cout<<"Event " <<eventNum <<" not vetoed; CONTINUING  -------------------->>>>>>>>>>>> "<<std::endl;
      if (_nelectron == 1 && _nmuon == 0) {
      std::cout << "\n::Electron + jets channel:: " <<std::endl;
     _dR_ph0lep = deltaR(iso_photons[0], electrons[0]);
     _dR_ph1lep = deltaR(iso_photons[1], electrons[0]);
     _dR_lepjet = deltaR(jets[0], electrons[0]); 
     lepton = electrons[0].momentum();
     std::cout<<"\nlepton photon variables Updated"<<std::endl;
      }
      else if (_nelectron == 0 && _nmuon == 1) {
        std::cout << "\n::Muon + jets channel:: " <<std::endl;
        _dR_ph0lep = deltaR(iso_photons[0], muons[0]); 
        _dR_ph1lep = deltaR(iso_photons[1], muons[0]); 
        _dR_lepjet = deltaR(jets[0], muons[0]); 
        lepton = muons[0].momentum();
     std::cout<<"\nlepton photon variables Updated"<<std::endl;
      }
      _dR_ph0jet = deltaR(iso_photons[0], jets[0]);
      _dR_ph1jet = deltaR(iso_photons[1], jets[0]);
      _dR_ph0ph1 = deltaR(iso_photons[0], iso_photons[1]);

     std::cout<<"\nR between jet and photon, ph-ph Updated"<<std::endl;

       //Calculating momenta and stuff for ttgg
      if(foundT && foundTBar) {
      std::cout << "\n::Calculating ttgg kinematics:: " << std::endl; 
      std::cout << "Photon 0th is : " <<iso_photons[0];
      std::cout << "Photon 1st is : " <<iso_photons[1];
      std::cout << "Delta R between the photons : "<<_dR_ph0ph1; 
      std::cout << "Photon 0th momentum is : " <<iso_photons[0].momentum()<<std::endl;
      std::cout << "Photon 1st momentum is : " <<iso_photons[1].momentum()<<std::endl;
	  ttgg = top + tbar + iso_photons[0].momentum() + iso_photons[1].momentum();
      std::cout<<" ttgg momentum : "<<ttgg<<std::endl;
	 _mttgg = ttgg.mass()/GeV;
      std::cout<<" ttgg mass : "<<_mttgg<<std::endl;
     _pTttgg = ttgg.pT()/GeV;
      std::cout<<" ttgg transverse momentum : "<<_pTttgg<<std::endl;
	 _h["offtop_b4"]->fill(0, e.weight());
      }
      else { _h["offtop_b4"]->fill(1, e.weight());  }

      // l+jets selection
  //    if(!(((_nelectron == 1 && _nmuon == 0 && abs(_m_el_ph0 - 91.188) > 5. && abs(_m_el_ph1 - 91.188) > 5.) || (_nelectron == 0 && _nmuon == 1)) && _nphoton==2 && _njet>=4 && _nbjet>=1 && _dR_ph0lep > 0.4 && _dR_ph1lep > 0.4 && _dR_ph0ph1 >= 0.4)) {std::cout<<"***Event vetoed at event level selection***"<<std::endl; vetoEvent;}
     if(!( _dR_ph0ph1 >= 0.4)) {std::cout<<"***Event vetoed at event level selection***"<<std::endl; vetoEvent;}

      std::cout<<"\n Event processing finished, heading to histograms"<<std::endl;

      std::cout<<"--------------------------------Start filling histograms----------------------------"<<std::endl;
      std::cout<<"----->>>>>>>>>>>>>>>>>>>>>>------Start filling Observables---<<<<<<<<<<<<<<<<------"<<std::endl;
      _h["photon_pT0"]->fill(photons[0].pT()/GeV, e.weight());
      _h["photon_pT1"]->fill(photons[1].pT()/GeV, e.weight());
      _h["photon_abseta0"]->fill(fabs(photons[0].eta()), e.weight());
      _h["photon_abseta1"]->fill(fabs(photons[1].eta()), e.weight());
      _h["lepton_pT"]->fill(lepton.pT()/GeV, e.weight());
     _h["lepton_abseta"]->fill(fabs(lepton.eta()), e.weight());
      _h["leading_jet_pT"]->fill(jets[0].pT()/GeV, e.weight());
      _h["leading_jet_abseta"]->fill(fabs(jets[0].eta()), e.weight());
      _h["subleading_jet_pT"]->fill(jets[1].pT()/GeV, e.weight());
      _h["subleading_jet_abseta"]->fill(fabs(jets[1].eta()), e.weight());
      _h["dR_ph0lep"]->fill(_dR_ph0lep, e.weight());
      _h["dR_ph1lep"]->fill(_dR_ph1lep, e.weight());
      _h["dR_lepjet"]->fill(_dR_lepjet, e.weight());
      _h["dR_ph0jet"]->fill(_dR_ph0jet, e.weight());
      _h["dR_ph1jet"]->fill(_dR_ph1jet, e.weight());
      _h["dR_ph0ph1"]->fill(_dR_ph0ph1, e.weight());

      _h["mtt"]->fill(_mtt, e.weight());
      _h["pTtt"]->fill(_pTtt, e.weight());
      _h["mttgg"]->fill(_mttgg, e.weight());
      _h["pTttgg"]->fill(_pTttgg, e.weight());
      _h["MET"]->fill(_met, e.weight());
      _h["N_jet"]->fill(_njet, e.weight());
      _h["N_el"]->fill(_nelectron, e.weight());
      _h["N_mu"]->fill(_nmuon, e.weight());
      _h["N_ph"]->fill(_nphoton, e.weight());
      _h["N_bjet"]->fill(_nbjet, e.weight());
     std::cout<<"\n Number of objects Done\n"<< std::endl;

     // Passed cuts, so get the weight
     _fidWeights += e.weight();
     std::cout<<"\nEvent not vetoed "<<eventNum<<" so updated "<<std::endl;
     std::cout<<"-----------------------------------------DONE with the event-----------------------------"<<std::endl;
     eventNum++;
    }  // Analyze ends


    /// Normalise histograms etc., after the run
    void finalize() {

      const double eff = _fidWeights/_totalWeights;
      const double err = sqrt(eff*(1-eff)/numEvents());

      // Compute fiducial cross-section in fb
      const double fidCrossSection = eff * crossSection()/femtobarn;
      const double fidCrossSecError = err * crossSection()/femtobarn;
       std::cout<<":::::::::::::::::::::FINALIZE:::::::::::::::::::::::::"<<std::endl;
      // Print out result
      MSG_INFO("==================================================");
      MSG_INFO("==== Total cross-section: " << 1.*crossSection()/femtobarn<< " fb");
      MSG_INFO("==== Fiducial cross-section: " << fidCrossSection << " fb");
      MSG_INFO("==== selected weighted events: " << _fidWeights << ", total weighted events: " << _totalWeights);
      MSG_INFO("==================================================");
      MSG_INFO("==== Selection efficiency: " << eff << " +/- " << err << " (statistical error)");
      MSG_INFO("==================================================");
      MSG_INFO("==== Fiducial cross-section Error : " << fidCrossSecError << " fb");
      MSG_INFO("==================================================");

      const double normto(crossSection() / femtobarn / sumOfWeights());
      for (auto &hist : _h) {  
	scale(hist.second, normto);
	//normalize(hist.second);
      }

    } /// finalize() end

    /// @name Histograms
    private:
    map<string, Histo1DPtr> _h;
    int eventNum = 0;
    double _fidWeights;
    double _totalWeights;
    double _mtt = -20.; 
    double _pTtt = -20.;
    double _mttgg = -20.; 
    double _pTttgg = -20.;
    double _met;
    double _dR_ph0lep;
    double _dR_ph1lep;
    double _dR_ph0jet;
    double _dR_ph1jet;
    double _dR_ph0ph1;
    double _dR_lepjet;
    int _nelectron;
    int _nmuon;
    int _nphoton;
    int _njet;
    int _nbjet;

  }; /// Analysis class end

  // The hook for the plugin system
  DECLARE_RIVET_PLUGIN(Ac_ttg_test);

} 
