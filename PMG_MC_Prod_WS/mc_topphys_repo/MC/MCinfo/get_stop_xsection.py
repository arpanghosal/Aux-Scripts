#!/usr/bin/python
#
# liza.mijovic_AT_cern.ch
# 
# references: 
# [1] t-channel: N. Kidonakis, Phys. Rev. D 83, 091503(R) (2011) [arXiv:1103.2792 [hep-ph]]
# [2] s-channel: N. Kidonakis, Phys. Rev. D 81, 054028 (2010) [arXiv:1001.5034 [hep-ph]]
# [3] tW channel: N. Kidonakis, Phys. Rev. D 82, 054018 (2010) [arXiv:1005.4451 [hep-ph]]
# 
# the mass dependence values have been passed to ATLAS by N. Kidonakis and collected
# into the fit functions used by the script by Reinhard Schwienhorst
# the fit functions reproduce the values passed by Kidonakis to ~ 1%
# (much smaller than the approx NNLO scale and PDF uncertainties )
# note that for the top mass 172.5 GeV the exact value passed by Kidonakis is printed out
#

import math
import sys

if (len(sys.argv[1:2]) == 1):

    # check if a valid mass is passed
    try:
        float(sys.argv[1:2][0])
    except ValueError:
        print "-------------------------------------------------------------------------------"
        print " returns the approx. NNLO x-section for single top t-, s-, Wt- chan            "
        print " run like:                                                                     "
        print " python get_stop_xsection.py 170.0                                             "
        print " in order to get reference approx. NNLO x-sections [pb] for m_t=170.0 GeV      "
        print " run with no args:                                                             "        
        print " python get_stop_xsection.py                                                   "
        print " in order to get to get a table for all MC12 top mass values                   "        
        print "-------------------------------------------------------------------------------"
        sys.exit(1)
        
    m_t_arr=[ float(sys.argv[1:2][0]) ]
else:
    m_t_arr=[ 140, 150, 160, 165, 167.5, 170, 172.5, 175, 177.5, 180, 190, 200, 210 ]

# script parameters
# PDG2010 BR of W->lepton
BR_Wlept=0.108

# MC12 reference mt
m_t_ref=172.5

# reference x-sections for MC12 reference mt:
# tchan: 64.57 
tcref_m_t_ref=64.57
# schan.: 4.63
scref_m_t_ref=4.63
# tW-chan: 15.74 +1.17 -1.21 pb
Wtcref_m_t_ref=15.74

# t-chan. fit function mass power coefficients
tc=[ 9.18, 5.549, -0.0687, 0.00030148, -0.0000004575, 0.0 ]
# s-chan. fit function mass power coefficients
sc=[ 966.17, -23.8643, 0.24165, -0.00124087, 0.00000321211, -0.0000000033412 ]
# Wt-chan. fit function mass power coefficients
Wtc= [ 866.8,  -19.5274, 0.188947, -0.00095215, 0.0000024561, -0.0000000025686 ]

# printout
print "|mass  [GeV]|  t-ch(lept.)  [pb]| s-ch(lept.)  [pb]| Wt-ch  [pb]|"

for m_t in m_t_arr:

    # reset x-section values
    tcref=0
    scref=0
    Wtcref =0

    # do not use polynomial approximation
    if m_t==172.5: 
        tcref=tcref_m_t_ref
        scref=scref_m_t_ref
        Wtcref=Wtcref_m_t_ref
        
    # use polinomial approximation    
    else:
        for i in range(6):
            
            mpow=math.pow(float(m_t),i)
            
            tcref+=tc[i]*mpow
            scref+=sc[i]*mpow
            Wtcref+=Wtc[i]*mpow
            
    # single lepton numbers         
    tcrefslept=tcref*BR_Wlept
    screfslept=scref*BR_Wlept
    
    print ("|%.1f|" % m_t), ("%.2f" % tcref), ("(%.2f)|" % tcrefslept), ("%.2f" % scref), ("(%.2f)|" % screfslept), ("%.2f|" % Wtcref)

sys.exit(0)



## NB: 172.50 value is not exactly equal to the reference values due to fit approximation
## for 172.5 use MC11 reference:
## 172.5 64.57 4.63 15.74

