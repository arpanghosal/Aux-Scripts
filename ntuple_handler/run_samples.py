# Name changes in config file
import sys
import os

def modify_config_file(argument):
    original_config_file = "process.config"  
    new_config_file = f"process_{argument}.config"
    try:
        with open(original_config_file, 'r') as file:
            filedata = file.read()

        # Modify Job and NtupleFiles names
        filedata = filedata.replace('Job: "ttbar_templates"', f'Job: "{argument}_templates"')
        filedata = filedata.replace('NtupleFiles: mc16*ttbar_FS4*', f'NtupleFiles: mc16*{argument}*')

        with open(new_config_file, 'w') as file:
            file.write(filedata)

        #Run fitter commands
        os.system(f"trex-fitter n {new_config_file}")
        os.system(f"trex-fitter w {new_config_file}")
        os.system(f"trex-fitter d {new_config_file}")

        print(f"Files modified and saved, trex-fitter executrd\n")
    except FileNotFoundError:
        print(f"Error: {original_config_file} Not Found")
    except Exception as e:
        print(f"An error occurred: {e}")

# To use with command line arguments, you would call the function as follows:
# modify_config_file(sys.argv[1]) if len(sys.argv) > 1 else print("No argument provided")

if len(sys.argv) > 1:
    modify_config_file(sys.argv[1])
else:
    print("No argument provided")
