#!/bin/bash

dsids=(412147 366140 500800 504554 502957 502958 504553 504689 500537 510573 510574 412089 412120 412006 600870 600871 )
#start_no=366140
#end_no=366154
start_no=411032
end_no=411037

numbers=( $(seq $start_no $end_no) )

for i in "${numbers[@]}"
do
  # Run a command for each element
  rucio ls mc16_13TeV.$i.*HITS*
  echo "Processing $i"
  # command_to_run "$fruit"
done

# Iterate over each element in the array
#for i in "${dsids[@]}"
#do
#  rucio ls mc16_13TeV.$i.*HITS*
#  echo "Processing $i"
#done
#
