## Write the weights to a file :
import uproot
import glob
import fnmatch

def read_weight_and_write(file_paths, output_file_path):
    weight_names = ["weight_mc", "weight_pileup", "weight_jvt", "weight_leptonSF", "weight_photonSF", "weight_bTagSF_DL1r_Continuous"]
    
    try:
        with open(output_file_path, 'w') as output_file:
            for file_path in file_paths:
                print(f"Processing file: {file_path}")
                output_file.write(f"Processing file: {file_path}\n")
                averages = {}
                sums = {weight_name: 0 for weight_name in weight_names}
                counts = {weight_name: 0 for weight_name in weight_names}
                
                with uproot.open(file_path) as root_file:
                    tree = root_file["nominal"]
                    for weight_name in weight_names:
                        weight_values = tree[weight_name].array()                        
                        output_file.write(f"Value for {weight_name}:\n")
                        # Print the values
                        #print(f"Value for {weight_name}: ")
                        for value in weight_values:
                            if value < 0.5 or value > 10:
                                print(value)
                                output_file.write(f"Value not between 0.5 and 10 {value}\n")
                          
                        if isinstance(weight_values[0], (int, float)):
                                sums[weight_name] = sum(weight_values)
                                counts[weight_name] = len(weight_values)
           
                output_file.write(f"\nSums and Averages for {file_path}:\n")

                for weight_name in weight_names:
                    sum_value = sums[weight_name]
                    count_value = counts[weight_name]
                    average = sum_value / count_value if count_value > 0 else 0
                    output_file.write(f"{weight_name}: Sum={sum_value}, Average={average}\n")
                                
                output_file.write("\n")

        print(f"Written -> {output_file_path}")

    except Exception as e:
        print(f"Error: {e}")

def get_root_files_except_data(directory_path):
    try:
        all_files = glob.glob(f"{directory_path}/*.root")
        non_data_files = [file_path for file_path in all_files if not (fnmatch.fnmatch(file_path, "*data*.root") or fnmatch.fnmatch(file_path, "*H75*.root") or fnmatch.fnmatch(file_path, "*Herwig*.root"))] 
        return non_data_files

    except Exception as e:
        print(f"\nError: {e}")

if __name__ == "__main__":
    root_files = get_root_files_except_data("/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/v2sys_minintup")
    
    if root_files:
        output_file_path = "weight_sum_averages.txt"  # Specify the desired output file name
        read_weight_and_write(root_files, output_file_path)
    else:
        print("No valid ROOT files found.")
       
    print("Done with the weights")



## Single file read
#import uproot
#
#def read_weight_jvt_from_ntuple(file_path):
#    try:
#        # Open the ROOT file and get the "nominal" TTree
#        with uproot.open(file_path) as root_file:
#            tree = root_file["nominal"]
#
#            weight_jvt_values = tree["weight_jvt"].array()
#
#            for value in weight_jvt_values:
#                print(value)
#
#    except Exception as e:
#        print(f"Error: {e}")
#
#if __name__ == "__main__":
#    read_weight_jvt_from_ntuple("/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/v2sys_minintup/mc16e_TOPQ1_Zjets.merged.root")

##Multiple files:
#import uproot
#import glob
#import fnmatch
#
#
#def read_weight_from_ntuple(file_paths):
#    #weight_names = ["weight_mc", "weight_pileup", "weight_jvt", "weight_leptonSF", "weight_photonSF", "weight_bTagSF_DL1r_70"]
#    weight_names = ["weight_mc", "weight_pileup", "weight_jvt", "weight_leptonSF", "weight_photonSF", "weight_bTagSF_DL1r_Continuous"]
#    try:
#
#        for file_path in file_paths:
#            print(f"Processing file: {file_path}")
#            # Open the ROOT file and get the "nominal" TTree
#            with uproot.open(file_path) as root_file:
#                tree = root_file["nominal"]
#
#                # Read the "weight_{}" branch
#                for weight_name in weight_names:
#                    weight_values = tree[weight_name].array()
#
#                    # Print the values
#                    print(f"Value for {weight_name}: ")
#                    for value in weight_values:
#                        if value < 0.8 or value > 1.1 :
#                             print(value)
#
#    except Exception as e:
#        print(f"Error: {e}")
#
#
#def get_root_files_except_data(directory_path):
#    try:
#        # Use glob to get a list of all ROOT files in the directory
#        all_files = glob.glob(f"{directory_path}/*.root")
#        
#        # Filter out files that match the pattern "data*.root"
#        non_data_files = [file_path for file_path in all_files if not fnmatch.fnmatch(file_path, "*data*.root")]
#
#        return non_data_files
#
#    except Exception as e:
#        print(f"Error: {e}")
#
#if __name__ == "__main__":
#    root_files = get_root_files_except_data("/afs/cern.ch/user/a/aghosal/eos/ljets_ntuples/v2sys_minintup")
#    print(root_files)
#    if root_files:
#       read_weight_from_ntuple(root_files)   
#


