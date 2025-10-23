#!/bin/bash

filelist=$1
echo "$filelist"

while IFS= read -r line;
do
    echo $line
    file="${line}"
    root -l -b -q $file

done < "$filelist"
