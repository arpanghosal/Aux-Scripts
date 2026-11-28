#
# Running Rivet over an EVNT container on the grid
#
###################################################



theApp.EvtMax = -1

import AthenaPoolCnvSvc.ReadAthenaPool

from AthenaCommon.AlgSequence import AlgSequence
job = AlgSequence()

from Rivet_i.Rivet_iConf import Rivet_i
rivet = Rivet_i()
import os
rivet.AnalysisPath = os.environ['PWD']

rivet.Analyses += [ 'tty_NLO_diffcross_ATLAS_TEST' ]

#rivet.RunName = ''
rivet.HistoFile = 'MyOutput_ttyprodDL.yoda.gz'

rivet.CrossSection = 1.5738428		# cross section production
#rivet.IgnoreBeamCheck = True
#rivet.SkipWeights = True
job += rivet
