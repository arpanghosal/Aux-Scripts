#!/usr/bin/python
#
# liza.mijovic_AT_cern.ch
#
# evaluate single top x-section uncertainty for t,s,tW chan.
# takes no args, prints out MC11 defaults
#
# values and uncertainties provided by R. Schwienhorst and N. Kidonakis
#
##-------------------------------------------------------------------------
# The (MSTW2008 NNLO) values passed by N. Kidonakis are:
#
# format: value [mass_unc.] scale_unc. (PDF_unc.) 
# [mass: for Delta Mt=+-1 GeV]
# scale: indep. variation of mu_R, mu_F by 1/2 and 2
# () PDF unc.: 90% CL
# 
# for Delta Mt=+-1 GeV and 90% CL t
# 1) t-channel
# a) top: 41.92  [+- 0.38]  +- 0.83 (+1.59 -0.21) pb      
# b) antitop 22.65  [+- 0.23]   +- 0.50 (+0.68 -0.91)  pb 
# 
# 2) s-channel
# a) top: 3.19  [+- 0.07[   +- 0.06 (+0.13 -0.10) pb         
# b) antitop: 1.44  [+- 0.03[   +-0.01 (+0.06 -0.07) pb     
#  
# 3) tW production                                      
# a) top: 7.87 [+- 0.14] +- 0.20 (+0.55 -0.57) pb 
# b) same for antitop
#
##-------------------------------------------------------------------------

import math

#-------------------------------------------------------------------------
# t-chan.: values and uncertainties, for t and tbar, for +(p) and -(m)
xtt=41.92
xttbar=22.65
uttp=[ 0.38, 0.83, 1.59 ]
uttm=[ 0.38, 0.83, 0.21 ]
uttbarp=[ 0.23, 0.50, 0.68 ]
uttbarm=[ 0.23, 0.50, 0.91 ]

# s-chan.: values and uncertainties, for t and tbar, for +(p) and -(m)
xst=3.19
xstbar=1.44
ustp=[ 0.07, 0.06, 0.13 ]
ustm=[ 0.07, 0.06, 0.10 ]
ustbarp=[ 0.03, 0.01, 0.06 ]
ustbarm=[ 0.03, 0.01, 0.07 ]

# Wt-chan.: values and uncertainties, for t and tbar, for +(p) and -(m)
xtWt=7.87
xtWtbar=7.87
utWtp=[ 0.14, 0.20, 0.55 ]
utWtm=[ 0.14, 0.20, 0.57 ]
utWtbarp=[ 0.14, 0.20, 0.55 ]
utWtbarm=[ 0.14, 0.20, 0.57 ]

#-------------------------------------------------------------------------
# individual contributions sum for top and antitop
# MC11: 68% CL PDF unc., MC12: 90% CL PDF unc.

xt=xtt+xttbar
xs=xst+xstbar
xtW=xtWt+xtWtbar

utp = []
utm = []

usp = []
usm = []

utWp = []
utWm = []

for i in range(0,3):
   
    utp.append(uttp[i]+uttbarp[i])
    utm.append(uttm[i]+uttbarm[i])

    usp.append(ustp[i]+ustbarp[i])
    usm.append(ustm[i]+ustbarm[i])

    utWp.append(utWtp[i]+utWtbarp[i])
    utWm.append(utWtm[i]+utWtbarm[i])   

# total uncertainty
# MC11: adding scale and PDF uncertainties linearly, skipping mass unc.
# MC12: adding scale and PDF uncertainties in quadrature, skipping mass unc. 

utptot2=utmtot2=usptot2=usmtot2=utWptot2=utWmtot2=0

for i in range(1,3):
    utptot2+=utp[i]*utp[i]
    utmtot2+=utm[i]*utm[i]
    
    usptot2+=usp[i]*usp[i]
    usmtot2+=usm[i]*usm[i]
    
    utWptot2+=utWp[i]*utWp[i]
    utWmtot2+=utWm[i]*utWm[i]    

print "\n================================================================"
print "MC12 total values:"
print "\n t-chan. total MC12:"
print "%.2f +%.2f -%.2f pb" % (xt,math.sqrt(utptot2),math.sqrt(utmtot2))

print "\n s-chan. total MC12:"
print "%.2f +%.2f -%.2f pb" % (xs,math.sqrt(usptot2),math.sqrt(usmtot2))

print "\n tW-chan. total MC12:"
print "%.2f +%.2f -%.2f pb" % (xtW,math.sqrt(utWptot2),math.sqrt(utWmtot2))

print "-------------------------------------------------------------------"
print "mass [+- 1 GeV], scale and PDF(90%CL):"

print "\n t-chan. top + antitop:"
for i in range(0,3):
    print "+%.2f -%.2f" % (utp[i],utm[i]),

print "\n s-chan. top + antitop:"    
for i in range(0,3):
    print "+%.2f -%.2f" % (usp[i],usm[i]),

print "\n tW-chan. top + antitop:" 
for i in range(0,3):
    print "+%.2f -%.2f" % (utWp[i],utWm[i]),

#-------------------------------------------------------------------------
