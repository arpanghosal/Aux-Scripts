### File Name and Ntuple config

07 Aug 2023:
- Prepared weights.py to read weights from ntuples in bulk. All weights in weight_names array have values near around 1, not even negative - fine.


- check_weight.sh 
  Setup ATLAS configuration and run weights.py

- weights.py
  open all ROOT ntuples -> open nominal -> get weights -> write to output (avg sum of weights) 

- read_txt.py
  strip text from avg sum, print weights

