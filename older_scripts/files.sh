#! /bin/bash
#Script to write the folders and files into A_dsid.txt from within a directory

for d in */; do
    echo -e "$d" >> A_dsid.txt
    ls "$d" >> A_dsid.txt
    echo -e "############################################\n" >> A_dsid.txt
done
