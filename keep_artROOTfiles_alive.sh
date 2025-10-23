#!/bin/bash

filelist=$1
echo "$filelist"

while IFS= read -r line;
do
    echo $line
    file="${line}"
    lar -c eventdump.fcl -s $file -n 1

done < "$filelist"
