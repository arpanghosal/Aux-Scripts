#! /bin/bash
# eg of mount.sh script; needs to run as superuser.  (sudo <path>/mount.sh)
mount -t cvmfs atlas.cern.ch /cvmfs/atlas.cern.ch
mount -t cvmfs atlas-condb.cern.ch /cvmfs/atlas-condb.cern.ch
mount -t cvmfs atlas-nightlies.cern.ch /cvmfs/atlas-nightlies.cern.ch
mount -t cvmfs sft.cern.ch /cvmfs/sft.cern.ch
mount -t cvmfs unpacked.cern.ch /cvmfs/unpacked.cern.ch
