"""
16.02.2023
While running this script, there were some py_initialize encodings errors, which didn't go away even with $ unset PYTHONPATH.
Setting up latest root version $lsetup "root 6.26.08-x86_64-centos7-gcc11-opt"  -  worked.
"""

#!/usr/bin/env python
import os
import subprocess

# get command line options and arguments
from optparse import OptionParser
parser = OptionParser(usage = "usage: %prog <DSID> <rtag>", version="%prog $Id: $")
parser.add_option("-v", "--verbose", dest="verbose", action="store_true", help="print more information (default: %default)")
parser.add_option("-d", "--details", dest="details", action="store_true", help="show detailed history of datasets (default: %default)")
parser.set_defaults(verbose=False,details=False)


(options, args) = parser.parse_args()

def execute_command(command, verbose=options.verbose):

    if verbose:
        print(command)

    # execute command
    #completed_process  = subprocess.run(command.split(" "))
    #if completed_process.returncode != 0:
    #    print(f"Error with {command} {result}")
    #else:
    result = subprocess.check_output(command.split(" "),encoding="UTF-8",universal_newlines=True)
    return result.split("\n")



dsid=args[0]
rtag=args[1]
search_pattern="mc16_13TeV." + dsid + ".*.recon.AOD.e*_" + rtag
print (f"Searching for {search_pattern}")

#get list of containers
container = execute_command("rucio ls --short " + search_pattern)
for c in container:
    if c != "":
        tags = c.split(".")[-1]
        ## accept only 3tag container
        if len(tags.split("_")) == 3:
            print("============================================")
            print(f"Found 3 tag container {c}")
            print("============================================")
            etag   = tags.split("_")[0]
            simtag = tags.split("_")[1]
            if simtag[0] == "s":
                print("This is a FullSim sample")
            else:
                print("This is an AF2 sample")

            # first check if container has content
            content=execute_command("rucio list-content --short " + c)
            if len(content) == 1:
                print("... container is empty! \n")
                if options.details:
                    print("Checking history ...")
                    history=execute_command("rucio list-content-history " + c + " | grep DATASET")
                    for d in history:
                        if (d != ""):
                            ds = d.split()[1]
                            print(f"Found {ds} with the following history:")
                            cmd="rucio list-rules-history " + ds
                            subprocess.run(cmd.split())
                print("checking if HITS are still available")
                simds = execute_command("rucio ls --short  mc16_13TeV." + dsid + ".*.simul.HITS." + etag + "_" + simtag)
                for sd in simds:
                    if (sd != ""):
                        sim_events = execute_command("rucio list-files  " + sd + "| grep \"Total files\"")
                        print(sim_events[0])
            else:
                total_events = 0
                for d in content:
                    if d != "":
                        events = execute_command("rucio get-metadata " + d + " | grep events")[0].split(" ")[-1]
                        total_events += int(events)
                  
                print(f".... with {total_events} events")




#      pos=`echo $ds | grep -b -o "_a" | awk -F":" '{print $1}'`
#      appendix=`echo ${ds:$pos:6}`
#      echo $appendix
#      for j in `rucio ls --short mc16_13TeV.${DSID}.*.simul.HITS.*${appendix}`;
#      do
#        rucio list-files $j | grep "Total events"
#      done
#    fi
