// -*- C++ -*-
#include "Rivet/Analysis.hh"
#include "Rivet/Projections/FinalState.hh"
#include "Rivet/Projections/ChargedFinalState.hh"
#include "Rivet/Projections/FastJets.hh"
#include "Rivet/Projections/VetoedFinalState.hh"
#include "Rivet/Projections/InvisibleFinalState.hh"
#include "Rivet/Projections/DressedLeptons.hh"
#include "Rivet/Projections/PromptFinalState.hh"

namespace Rivet {

  /// @brief ttbar + gamma at 13 TeV
  class Ac_ttg_test : public Analysis {
  public:


    // Constructor
    RIVET_DEFAULT_ANALYSIS_CTOR(Ac_ttg_test);


    // Book histograms and initialise projections before the run
    void init() {

      // Set running mode (default is both channels)
      _mode = 1;
      if ( getOption("LMODE") == "SINGLE" )   _mode = 1;
      if ( getOption("LMODE") == "DILEPTON" ) _mode = 2;
      if ( getOption("LMODE") == "ALL" )      _mode = 3;

      // Cuts
      Cut eta_full = Cuts::abseta < 5.0;
      Cut lepCuts  = Cuts::abseta < 2.5 && Cuts::pT > 25.0*GeV;
      Cut lepCutsVeto = Cuts::abseta < 2.5 && Cuts::pT > 7.0*GeV;

      // Charged particles for signal photon isolation
      declare(ChargedFinalState(), "CFS");

      // Signal photons
      PromptFinalState photons(Cuts::abspid == PID::PHOTON && Cuts::pT > 15*GeV && Cuts::abseta < 2.5);
      declare(photons, "Photons");

      // Invisibles
      InvisibleFinalState prompt_invis(true, true); // require promptness & allow from prompt tau decays

      // Leptons
      PromptFinalState leptons(Cuts::abspid == PID::MUON || Cuts::abspid == PID::ELECTRON, true);

      // Dress the leptons
      FinalState dressPhotons(Cuts::abspid == PID::PHOTON);
      DressedLeptons dressedLeptons(dressPhotons, leptons, 0.1, lepCuts);
      declare(dressedLeptons, "DressedLeptons");
      // Full dressed leptons
      DressedLeptons fulldressedleptons(dressPhotons, leptons, 0.1, eta_full);

      // Add new lepton collection for veto of 2nd lepton pt > 7 GeV
      DressedLeptons vetodressedLeptons(dressPhotons, leptons, 0.1, lepCutsVeto);
      declare(vetodressedLeptons, "VetoDressedLeptons");

      // Jet alg input
      VetoedFinalState vfs;
      vfs.addVetoOnThisFinalState(fulldressedleptons);
      vfs.addVetoOnThisFinalState(prompt_invis);

      // Jet clustering
      FastJets jets(vfs, FastJets::ANTIKT, 0.4, JetAlg::Muons::ALL, JetAlg::Invisibles::ALL);
      declare(jets, "Jets");

      // Book histograms
      dualbook("sldl_ph0_pt", {20,40,60,75,95,115,135,160,200,260,500});
      dualbook("sldl_ph0_abseta", {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});
      dualbook("sldl_ph1_pt", {20,40,60,75,95,115,135,160,200,260,500});
      dualbook("sldl_ph1_abseta", {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});

      if (_mode == 1 || _mode == 3) { // Single lepton channel
        dualbook("sl_ph0_pt", {20,40,60,75,95,115,135,160,200,260,500});
        dualbook("sl_ph0_abseta", {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});
        dualbook("sl_ph0_l_dR", {0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        dualbook("sl_ph0_bjet_dR", {0.4,0.8,1.3,1.9,2.6,3.4});
        dualbook("sl_ph1_pt", {20,40,60,75,95,115,135,160,200,260,500});
        dualbook("sl_ph1_abseta", {0.0,0.2,0.4,0.6,0.8,1.0,1.2,1.7,2.37});
        dualbook("sl_ph1_l_dR", {0.4,0.8,1.2,1.6,2.0,2.4,2.8,3.4});
        dualbook("sl_ph1_bjet_dR", {0.4,0.8,1.3,1.9,2.6,3.4});
        dualbook("sl_l_jet_dR", {0.4,0.8,1.3,1.9,2.6,3.4});
        dualbook("sl_leading_jet_pt", {25,80,140,200,300,450});
      }

    }


    void analyze(const Event& event) {

      FourMomentum lepton(0.,0.,0.,0.);

      // Fetch objects
      Particles photons                     = apply<PromptFinalState>(event, "Photons").particlesByPt();
      vector<DressedLepton> leptons         = apply<DressedLeptons>(event, "DressedLeptons").dressedLeptons();
      vector<DressedLepton> vetoleptons     = apply<DressedLeptons>(event, "VetoDressedLeptons").dressedLeptons();
      Jets jets                             = apply<JetAlg>(event, "Jets").jetsByPt(Cuts::abseta < 2.5 && Cuts::pT > 25*GeV);


      // Immediate veto on events without photon
      if (photons.empty())  vetoEvent;

      // Overlap removal of leptons near jets
      idiscardIfAnyDeltaRLess(leptons, jets, 0.4);
      idiscardIfAnyDeltaRLess(vetoleptons, jets, 0.4);

      // Photon isolation with overlap removal of jets near isolated photon
      Particles iso_photons;
      const ChargedFinalState& chargedFS = apply<ChargedFinalState>(event, "CFS");
      for (const Particle& ph : photons) {
        const double conePt = sum(chargedFS.particles(deltaRLess(ph, 0.2)), Kin::pT, 0.0);
        if (conePt/ph.pT() < 0.05) {
          iso_photons += ph;
          ifilter_discard(jets, deltaRLess(ph, 0.4));
        }
      }

      // Veto on events without two good photons
      if (iso_photons.size() < 2) vetoEvent;

      // Require at least one bjet
      Jets bjets;
      for (const Jet& jet : jets) {
       if (jet.bTagged(Cuts::pT > 5*GeV)) bjets += jet;
      }
      if (bjets.empty()) vetoEvent;


      const Particle& photon0 = iso_photons[0];
      const Particle& photon1 = iso_photons[1];
      // Apply cuts to isolated photon, after requiring exactly 1 photon
      if (photon0.pT() <= 20*GeV || photon0.abseta() >= 2.37) vetoEvent;
      if (photon1.pT() <= 20*GeV || photon1.abseta() >= 2.37) vetoEvent;

      // Veto event if photon too close to a lepton
      if ( any(leptons, deltaRLess(photon0, 0.4)) )  vetoEvent;
      if ( any(leptons, deltaRLess(photon1, 0.4)) )  vetoEvent;

      if ( deltaR(photon0, photon1) < 0.4) vetoEvent;

      // Fill histos in single lepton channel, last bin contains overflow events
      if (_mode == 1 || _mode == 3) {
        if (jets.size() >= 4 && leptons.size() == 1 && vetoleptons.size() < 2) {

          double mindR_ph1_l = 1e3;
          double mindR_ph0_l = 1e3;
          for (const DressedLepton& lep : leptons) {
            double dr0 = deltaR(photon0, lep);
            if (dr0 <  mindR_ph0_l)  mindR_ph0_l = dr0;
          }
          if (mindR_ph0_l >= 3.4)  mindR_ph0_l = 3.;


          for (const DressedLepton& lep : leptons) {
            double dr1 = deltaR(photon1, lep);
            if (dr1 <  mindR_ph1_l)  mindR_ph1_l = dr1;
          }
          if (mindR_ph1_l >= 3.4)  mindR_ph1_l = 3.;


          // dRmin(photon,bjet)
          double mindR_ph0_bjet = 1e3;
          double mindR_ph1_bjet = 1e3;
          for (const Jet& bjet : bjets) {
            double dr0 = deltaR(bjet, photon0);
            if (dr0 < mindR_ph0_bjet) mindR_ph0_bjet = dr0;
          }
          if (mindR_ph0_bjet >= 3.4) mindR_ph0_bjet = 3.;


          for (const Jet& bjet : bjets) {
            double dr1 = deltaR(bjet, photon1);
            if (dr1 < mindR_ph1_bjet) mindR_ph1_bjet = dr1;
          }
          if (mindR_ph1_bjet >= 3.4) mindR_ph1_bjet = 3.;


          //dRmin(lepton,jet)
          double mindR_l_jet = 1e3;
          for (const DressedLepton& lep : leptons) {
            for (const Jet& jet : jets) {
              double dr = deltaR(lep, jet);
              if (dr < mindR_l_jet) mindR_l_jet = dr;
            }
          }
          if (mindR_l_jet >= 3.4) mindR_l_jet = 3.;

          double ph0_pt = photon0.pT();
          if (ph0_pt >= 500.) ph0_pt = 450.;
          double ph1_pt = photon1.pT();
          if (ph1_pt >= 500.) ph1_pt = 450.;


          double leading_jet_pt = jets[0].pT();
          if (leading_jet_pt >= 450.) leading_jet_pt = 405;

          dualfill("sl_ph0_pt",          ph0_pt/GeV);
          dualfill("sl_ph0_abseta",      photon0.abseta());
          dualfill("sl_ph0_l_dR",        mindR_ph0_l);
          dualfill("sl_ph0_bjet_dR",     mindR_ph0_bjet);
          dualfill("sl_ph1_pt",          ph1_pt/GeV);
          dualfill("sl_ph1_abseta",      photon1.abseta());
          dualfill("sl_ph1_l_dR",        mindR_ph1_l);
          dualfill("sl_ph1_bjet_dR",     mindR_ph1_bjet);
          dualfill("sl_l_jet_dR",        mindR_l_jet);
          dualfill("sl_leading_jet_pt",  leading_jet_pt/GeV);

        }
      }

    }



    void finalize() {

      // Normalise histogram to absolute fiducial cross section or to unity
      scale(_h, crossSection() / femtobarn / sumOfWeights());
      normalize(_n, 1.0, true);

    }


    void dualbook(const string& name, const std::initializer_list<double>& edges) {
      book(_h["abs_"+name], "abs_"+name, edges);
      book(_n["norm_"+name], "norm_"+name, edges);
    }

    void dualfill(const string& name, const double value) {
      _h["abs_"+name]->fill(value);
      _n["norm_"+name]->fill(value);
    }

  private:

    /// @name Histograms
    map<string, Histo1DPtr> _h, _n;

    size_t _mode;

  };

  // The hook for the plugin system
  RIVET_DECLARE_PLUGIN(Ac_ttg_test);
}

