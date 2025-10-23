#!/bin/bash

# Function to display usage
usage() {
  echo "Usage: $0 <dataset_name>"
  exit 1
}

# Check if exactly one argument is provided
if [ "$#" -ne 1 ]; then
  usage
fi

# Assign the argument to a variable
dataset_name="$1"

# Run the nohup command with the provided dataset name
nohup samweb prestage-dataset --defname="$dataset_name" &> "prestage_${dataset_name}.log" &
