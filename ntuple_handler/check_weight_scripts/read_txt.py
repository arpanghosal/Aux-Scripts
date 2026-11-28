import os

input_file_path = "weight_sum_averages.txt"  
output_file_path = "sums_average.txt"  

try:
    with open(input_file_path, 'r') as input_file, open(output_file_path, 'w') as output_file:
        for line in input_file:
            if "Value not between" not in line:
                print(line.strip())
                output_file.write(line)

except FileNotFoundError:
    print(f"Input file '{input_file_path}' not found.")
except Exception as e:
    print(f"An error occurred: {e}")

