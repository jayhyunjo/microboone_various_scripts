#!/bin/bash

inputlist=$1
outputfile=$2

# Define the output file name
output_file="$outputfile"

# Check if input.txt exists
if [ ! -f $inputlist ]; then
    echo "Error: $inputlist not found."
    exit 1
fi

# Read each line from input.txt and merge using hadd
while IFS= read -r file; do
    if [ -z "$file_list" ]; then
        file_list="$file"
    else
        file_list="$file_list $file"
    fi
done < $inputlist

# Run hadd with the collected files
hadd $output_file $file_list

echo "Merging complete. Output file: $output_file"
