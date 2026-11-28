#! /bin/bash

# Script to move folders with specific string (dsid) to the last argument given i.e. folder
# Eg - $ ./searchfiles.sh 345546 353434 Wty  -> Will move the folders with those dsids into Wty


for i in "$@"
do
  x=$(find . -name "*$i*" -type d)
  #echo $x
  mv $x ${!#}
done

#echo ${!#}
