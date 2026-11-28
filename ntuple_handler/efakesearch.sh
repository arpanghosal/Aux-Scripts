#! /bin/bash

log_directory="/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/Ntuples_v2/MINI_NTUP/Samples_with_Selection_PreCuts/SET_4/ejets/logs/"

# Loop through all *.root.log files in the directory
for log_file in "$log_directory"/*.root.log; do
  # Check if the file exists and is a regular file
  grep -H -C 1 "Efake" "$log_file"  | sed "s|$log_directory/||"
done

