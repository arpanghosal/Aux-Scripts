
theApp.EvtMax = -1
import os
import glob
from AthenaCommon.AppMgr import ServiceMgr as svcMgr
import AthenaPoolCnvSvc.ReadAthenaPool
from AthenaCommon.AlgSequence import AlgSequence
from Rivet_i.Rivet_iConf import Rivet_i
from GaudiSvc.GaudiSvcConf import THistSvc

svcMgr.EventSelector.InputCollections =[]
svcMgr.EventSelector.SkipBadFiles = True
svcMgr.EventSelector.BackNavigation = True
job = AlgSequence()


InputFolder = "/eos/home-a/aghosal/ttyy_samples/Jan2025_2To4_FidKFactorChecks/Updated_Fid_PS_DefinitionCheck/EVNT_NLO/" 
OutputRoot  = "user.aghosal_000001.ttyy_AtNLO.EVNT.root"
OutputYoda  = "user.aghosal_000001.ttyy_AtNLO.EVNT.yoda"
FileList = os.listdir(InputFolder)
for file in FileList:
    if not ".pool.root" in file and not "EVNT.root" in file:
        continue
    inputFile = InputFolder+file
    if os.path.exists(inputFile):
        svcMgr.EventSelector.InputCollections.append(inputFile)

rivet = Rivet_i("Rivet")
rivet.AnalysisPath = os.environ['PWD']
rivet.Analyses += [ 'Ac_ttg_test' ]
#rivet.HistoFile = OutputYoda
#rivet.HistoFile = OutputRoot
#rivet.DoRootHistos = True
#0.0125*0.5531
rivet.CrossSection = 0.0069
rivet.IgnoreBeamCheck = True
job += rivet
svcMgr += THistSvc()
svcMgr.THistSvc.Output = ["Rivet DATAFILE='"+OutputRoot+"' OPT='RECREATE'"]
