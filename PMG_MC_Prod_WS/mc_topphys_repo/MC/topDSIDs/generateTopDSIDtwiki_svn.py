import os,commands,sys,glob,pprint

WorkingDir = os.environ['PWD']

forceSVNretrieval = True

# =================================================================================
#  retrieve jobOptions from the given effort
# =================================================================================
def retrieveJobOpts(effort):
  os.system("rm -rf %s" % effort)
  os.system("mkdir -p %s" % effort)
  os.chdir(effort)
  svnPath = "svn+ssh://svn.cern.ch/reps/atlasoff/Generators/%sJobOptions/trunk/share" % effort
  print "retrieving [%s] DSID110xxx jobOptions..." % effort
  os.system("svn -q co %s/DSID110xxx/ DSID110xxx" % svnPath)
  print "retrieving [%s] DSID117xxx jobOptions..." % effort
  os.system("svn -q co %s/DSID117xxx/ DSID117xxx" % svnPath)
  print "retrieving [%s] DSID192xxx jobOptions..." % effort
  os.system("svn -q co %s/DSID192xxx/ DSID192xxx" % svnPath)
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
    # print key

    twikiTable += ('%EDITTABLE{}%\n')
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

# retrieve MC1X jobOptions from SVN
if forceSVNretrieval:
   retrieveJobOpts("MC11")
   retrieveJobOpts("MC12")

# retrieve reserved DSIDs done by the Top MC contacts
MC11_DSID_reserved_dict = retrieveReservedDSIDs("MC11")
MC12_DSID_reserved_dict = retrieveReservedDSIDs("MC12")

# get files from directory
MC12_DSID_110xxx_files = glob.glob('MC12/DSID110xxx/MC12*.py')
MC12_DSID_117xxx_files = glob.glob('MC12/DSID117xxx/MC12*.py')
MC12_DSID_192xxx_files = glob.glob('MC12/DSID192xxx/MC12*.py')
MC11_DSID_110xxx_files = glob.glob('MC11/DSID110xxx/MC11*.py')
MC11_DSID_117xxx_files = glob.glob('MC11/DSID117xxx/MC11*.py')
MC11_DSID_192xxx_files = glob.glob('MC12/DSID192xxx/MC12*.py')

# convert file listing to dictionaries (key:DSID, value:jobOptsName)
MC12_DSID_110xxx_dict = {}
MC12_DSID_117xxx_dict = {}
MC12_DSID_192xxx_dict = {}
MC11_DSID_110xxx_dict = {}
MC11_DSID_117xxx_dict = {}
MC11_DSID_192xxx_dict = {}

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

outfile = open("DSID_110xxx.txt", 'w')
for DSID in range(110000,111000):
  outStr = '| ' + str(DSID) + ' | '
  if DSID in MC11_DSID_110xxx_dict:
    outStr += 'Used([[%MC11joshare%/DSID110xxx/'+MC11_DSID_110xxx_dict[DSID]+']['+ MC11_DSID_110xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_110xxx_dict:
    outStr += 'Used([[%MC12joshare%/DSID110xxx/'+MC12_DSID_110xxx_dict[DSID]+']['+ MC12_DSID_110xxx_dict[DSID] +']]) | '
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
    outStr += 'Used([[%MC11joshare%/DSID117xxx/'+MC11_DSID_117xxx_dict[DSID]+']['+ MC11_DSID_117xxx_dict[DSID] +']]) | '
  else: 
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_117xxx_dict:
    outStr += 'Used([[%MC12joshare%/DSID117xxx/'+MC12_DSID_117xxx_dict[DSID]+']['+ MC12_DSID_117xxx_dict[DSID] +']]) | '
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
    outStr += 'Used([[%MC11joshare%/DSID192xxx/'+MC11_DSID_192xxx_dict[DSID]+']['+ MC11_DSID_192xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC11_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC11_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  if DSID in MC12_DSID_192xxx_dict:
    outStr += 'Used([[%MC12joshare%/DSID192xxx/'+MC12_DSID_192xxx_dict[DSID]+']['+ MC12_DSID_192xxx_dict[DSID] +']]) | '
  else:
    if DSID in MC12_DSID_reserved_dict:
      outStr += '%RED%Reserved for ' + MC12_DSID_reserved_dict[DSID] + '%ENDCOLOR% | '
    else:
      outStr += '%GREEN%Free%ENDCOLOR% | '
  #print outStr                                                                                                                                                        
  outfile.write("%s\n" % outStr)
#print ''                                                                                                                                                              
outfile.close()


# fill twiki text file
dict = {}
dict['DSID_110xxx.txt'] = 'xxxDSIDs110xxx'
dict['DSID_117xxx.txt'] = 'xxxDSIDs117xxx'
dict['DSID_192xxx.txt'] = 'xxxDSIDs192xxx'
fillTables('TopMCDSIDs.txt', dict)

# show twiki
# os.system('more TopMCDSIDs_twiki.txt')

print
print 'Done! please, check TopMCDSIDs_twiki.txt'

# remove temporal files
os.system("rm DSID_110xxx.txt")
os.system("rm DSID_117xxx.txt")
os.system("rm DSID_192xxx.txt")

if forceSVNretrieval:
  os.system("rm -rf MC11")
  os.system("rm -rf MC12")

# automatic update
os.system('cp TopMCDSIDs_twiki.txt default_dir_for_twiki')
print 'The following twiki has been updated: https://twiki.cern.ch/twiki/bin/viewauth/AtlasProtected/TopMCDSIDs'
print

# update SVN
#os.system('svn ci -m "update TopMC DSIDs"')

