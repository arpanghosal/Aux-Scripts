import os,commands,sys,glob,pprint

WorkingDir = os.environ['PWD']

forceCVMFSretrieval = True

groups_dsids = {'MC15': ['DSID411xxx', 'DSID412xxx', 'DSID413xxx', 'DSID414xxx', 'DSID410xxx'],
                'MC11' : ['DSID110xxx', 'DSID117xxx' ],
                'MC12' : ['DSID110xxx', 'DSID117xxx', 'DSID192xxx']}
# =================================================================================
#  retrieve jobOptions from the given effort
# =================================================================================
def retrieveJobOpts(effort):
  os.system("rm -rf %s" % effort)
  os.system("mkdir -p %s" % effort)
  os.chdir(effort)
  cvmfsPath = "/cvmfs/atlas.cern.ch/repo/sw/Generators/%sJobOptions/latest/share" % effort
  for dsid in groups_dsids[effort]:
      print "retrieving [%s] %s jobOptions..." % (effort, dsid)
      os.system("cp -r %s/%s/ %s/" %(cvmfsPath, dsid, dsid))
  os.chdir(WorkingDir)

# =================================================================================
#  retrieve reserved DSIDs
# =================================================================================
def retrieveReservedDSIDs(effort):
  DSID_reserved_dict = {}
  reservedfile = open("reservedDSIDs_%s.txt" % effort, "r")
  for line in reservedfile:
    if line.startswith("#") or line.startswith("\n"): continue
    line = line.rstrip('\r\n')
    # print line
    reservedDSID = line.split(',', 1)[0]
    comment = line.split(',', 1)[1]
    if comment.startswith(' '): comment = comment[1:]
    # print reservedDSID
    # print comment
    DSID_reserved_dict[int(reservedDSID)] = comment
  reservedfile.close()
  return DSID_reserved_dict

# =================================================================================
# function needs a string of filenames associated with xxxBLAHxxx
# =================================================================================
def fillTables(inTwikiPageFileName, fileTagDict):
  # open the inputfile
  inTwikiPageFile=open(inTwikiPageFileName,'r').read()

  # define output file name
  outTwikiPageFileName = inTwikiPageFileName.replace('.txt','_twiki.txt')

  # delete ouput file if it already exists
  os.system('rm -f '+outTwikiPageFileName)

  tmp = inTwikiPageFile
  for key,value in fileTagDict.iteritems():
    twikiTable = ''
    print "key ",key
    print "value ",value

    twikiTable += ('%EDITTABLE{}%\n')
    if ("410" in key) or ("411" in key) or ("412" in key) or ("413" in key) or ("414" in key):
      twikiTable += ('| *DSID* | *MC15* |\n')
    else:
      twikiTable += ('| *DSID* | *MC11* | *MC12* |\n')
    twikiTable += open(key,'r').read()
    tmp = tmp.replace(value,twikiTable)
    # print twikiTable
    # print tmp

  outTwikiPageFile=open(outTwikiPageFileName,'w')
  outTwikiPageFile.write(tmp)

# =================================================================================
# main
# =================================================================================

# retrieve MC1X jobOptions from cvmfs
if forceCVMFSretrieval:
   retrieveJobOpts("MC11")
   retrieveJobOpts("MC12")
   retrieveJobOpts("MC15")

# retrieve reserved DSIDs done by the Top MC contacts
MC11_DSID_reserved_dict = retrieveReservedDSIDs("MC11")
MC12_DSID_reserved_dict = retrieveReservedDSIDs("MC12")
MC15_DSID_reserved_dict = retrieveReservedDSIDs("MC15")

# get files from directory
MC12_DSID_110xxx_files = glob.glob('MC12/DSID110xxx/MC12*.py')
MC12_DSID_117xxx_files = glob.glob('MC12/DSID117xxx/MC12*.py')
MC12_DSID_192xxx_files = glob.glob('MC12/DSID192xxx/MC12*.py')
MC11_DSID_110xxx_files = glob.glob('MC11/DSID110xxx/MC11*.py')
MC11_DSID_117xxx_files = glob.glob('MC11/DSID117xxx/MC11*.py')
MC11_DSID_192xxx_files = glob.glob('MC11/DSID192xxx/MC11*.py')
MC15_DSID_410xxx_files = glob.glob('MC15/DSID410xxx/MC15*.py')
MC15_DSID_411xxx_files = glob.glob('MC15/DSID411xxx/MC15*.py')
MC15_DSID_412xxx_files = glob.glob('MC15/DSID412xxx/MC15*.py')
MC15_DSID_413xxx_files = glob.glob('MC15/DSID413xxx/MC15*.py')
MC15_DSID_414xxx_files = glob.glob('MC15/DSID414xxx/MC15*.py')

# convert file listing to dictionaries (key:DSID, value:jobOptsName)
MC12_DSID_110xxx_dict = {}
MC12_DSID_117xxx_dict = {}
MC12_DSID_192xxx_dict = {}
MC11_DSID_110xxx_dict = {}
MC11_DSID_117xxx_dict = {}
MC11_DSID_192xxx_dict = {}
MC15_DSID_410xxx_dict = {}
MC15_DSID_411xxx_dict = {}
MC15_DSID_412xxx_dict = {}
MC15_DSID_413xxx_dict = {}
MC15_DSID_414xxx_dict = {}

for item in MC12_DSID_110xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC12_DSID_110xxx_dict[int(DSID)] = item.replace('MC12/DSID110xxx/','')

for item in MC12_DSID_117xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC12_DSID_117xxx_dict[int(DSID)] = item.replace('MC12/DSID117xxx/','')

for item in MC12_DSID_192xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC12_DSID_192xxx_dict[int(DSID)] = item.replace('MC12/DSID192xxx/','')

for item in MC11_DSID_110xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC11_DSID_110xxx_dict[int(DSID)] = item.replace('MC11/DSID110xxx/','')

for item in MC11_DSID_117xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC11_DSID_117xxx_dict[int(DSID)] = item.replace('MC11/DSID117xxx/','')

for item in MC11_DSID_192xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC11_DSID_192xxx_dict[int(DSID)] = item.replace('MC11/DSID192xxx/','')

for item in MC15_DSID_410xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC15_DSID_410xxx_dict[int(DSID)] = item.replace('MC15/DSID410xxx/','')

for item in MC15_DSID_411xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC15_DSID_411xxx_dict[int(DSID)] = item.replace('MC15/DSID411xxx/','')

for item in MC15_DSID_412xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC15_DSID_412xxx_dict[int(DSID)] = item.replace('MC15/DSID412xxx/','')

for item in MC15_DSID_413xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC15_DSID_413xxx_dict[int(DSID)] = item.replace('MC15/DSID413xxx/','')

for item in MC15_DSID_414xxx_files:
  joSplit = item.split('.')
  DSID = joSplit[1]
  MC15_DSID_414xxx_dict[int(DSID)] = item.replace('MC15/DSID414xxx/','')


outfile = open("DSID_110xxx.txt", 'w')
for DSID in range(110000,111000):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC11_DSID_110xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc11joboptions/tree/master/share/DSID110xxx/'+MC11_DSID_110xxx_dict[DSID]+']['+ MC11_DSID_110xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_110xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc12joboptions/tree/master/share/DSID110xxx/'+MC12_DSID_110xxx_dict[DSID]+']['+ MC12_DSID_110xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC12_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC12_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  #print outStr
  outfile.write("%s\n" % outStr)
#print ''
outfile.close()

outfile = open("DSID_117xxx.txt", 'w')
for DSID in range(117000,118000):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC11_DSID_117xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc11joboptions/tree/master/share/DSID117xxx/'+MC11_DSID_117xxx_dict[DSID]+']['+ MC11_DSID_117xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_117xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc12joboptions/tree/master/share/DSID117xxx/'+MC12_DSID_117xxx_dict[DSID]+']['+ MC12_DSID_117xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC12_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC12_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  #print outStr
  outfile.write("%s\n" % outStr)
#print ''
outfile.close()


outfile = open("DSID_192xxx.txt", 'w')
for DSID in range(192000,192999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC11_DSID_192xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc11joboptions/tree/master/share/DSID192xxx/'+MC11_DSID_192xxx_dict[DSID]+']['+ MC11_DSID_192xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_192xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc12joboptions/tree/master/share/DSID192xxx/'+MC12_DSID_192xxx_dict[DSID]+']['+ MC12_DSID_192xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC12_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC12_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

outfile = open("DSID_410xxx.txt", 'w')
for DSID in range(410000,410999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC15_DSID_410xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc15joboptions/tree/master/share/DSID410xxx/'+MC15_DSID_410xxx_dict[DSID]+']['+ MC15_DSID_410xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC15_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC15_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

outfile = open("DSID_411xxx.txt", 'w')
for DSID in range(411000,411999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC15_DSID_411xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc15joboptions/tree/master/share/DSID411xxx/'+MC15_DSID_411xxx_dict[DSID]+']['+ MC15_DSID_411xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC15_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC15_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

outfile = open("DSID_412xxx.txt", 'w')
for DSID in range(412000,412999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC15_DSID_412xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc15joboptions/tree/master/share/DSID412xxx/'+MC15_DSID_412xxx_dict[DSID]+']['+ MC15_DSID_412xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC15_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC15_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

outfile = open("DSID_413xxx.txt", 'w')
for DSID in range(413000,413999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC15_DSID_413xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc15joboptions/tree/master/share/DSID413xxx/'+MC15_DSID_413xxx_dict[DSID]+']['+ MC15_DSID_413xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC15_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC15_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

outfile = open("DSID_414xxx.txt", 'w')
for DSID in range(414000,414999):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC15_DSID_414xxx_dict:
    outStr += 'Used([[https://gitlab.cern.ch/atlas-physics/pmg/infrastructure/mc15joboptions/tree/master/share/DSID414xxx/'+MC15_DSID_414xxx_dict[DSID]+']['+ MC15_DSID_414xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC15_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC15_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  outfile.write("%s\n" % outStr)
outfile.close()

# fill twiki text file
dict = {}
dict['DSID_110xxx.txt'] = 'xxxDSIDs110xxx'
dict['DSID_117xxx.txt'] = 'xxxDSIDs117xxx'
dict['DSID_192xxx.txt'] = 'xxxDSIDs192xxx'
dict['DSID_410xxx.txt'] = 'xxxDSIDs410xxx'
dict['DSID_411xxx.txt'] = 'xxxDSIDs411xxx'
dict['DSID_412xxx.txt'] = 'xxxDSIDs412xxx'
dict['DSID_413xxx.txt'] = 'xxxDSIDs413xxx'
dict['DSID_414xxx.txt'] = 'xxxDSIDs414xxx'
fillTables('TopMCDSIDs.txt', dict)

# show twiki
# os.system('more TopMCDSIDs_twiki.txt')

print
print 'Done! please, check TopMCDSIDs_twiki.txt'

# remove temporal files
print 'Removing the temporary files and folders'
os.system("rm DSID_110xxx.txt")
os.system("rm DSID_117xxx.txt")
os.system("rm DSID_192xxx.txt")
os.system("rm DSID_410xxx.txt")
os.system("rm DSID_411xxx.txt")
os.system("rm DSID_412xxx.txt")
os.system("rm DSID_413xxx.txt")
os.system("rm DSID_414xxx.txt")

if forceCVMFSretrieval:
  os.system("rm -rf MC11")
  os.system("rm -rf MC12")
  os.system("rm -rf MC15")

# automatic update
os.system('cp TopMCDSIDs_twiki.txt default_dir_for_twiki')
print 'The following twiki has been updated: https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/TopMCDSIDs'
print

# update SVN
#print "IC: Adding back in the ability to commit the updates to SVN."
#print "  : If there is problem, comment out lines in generateTopDSIDtwiki.py"
#print "   and investigate."
#os.system('svn ci -m "update TopMC DSIDs"')
