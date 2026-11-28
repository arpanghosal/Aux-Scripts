#! /bin/usr/

args=["process_ttgamma_NLO.config" "process_ttgamgam.config" "process_ttgamma_dec_LO.config"]



for arg in "${args[@]}"; do
    trex-fitter n  "$arg" 
    trex-fitter w  "$arg"
    trex-fitter d  "$arg"
done


#trex-fitter n process.config
#trex-fitter w process.config
#trex-fitter d process.config
#
#process_ttgamma_NLO.config
#process_ttgamgam.config
#process_ttgamma_dec_LO.config
