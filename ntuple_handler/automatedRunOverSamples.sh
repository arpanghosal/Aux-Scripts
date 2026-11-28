#!/bin/bash

# List of arguments
ARGS=("Vgamma" "Wty_nominal" "diboson" "singletop_schan" "singletop_tchan" "ttH346189" "ttV")

# Loop through the arguments and run the Python script
for arg in "${ARGS[@]}"; do
    python run_samples.py "$arg"
done


