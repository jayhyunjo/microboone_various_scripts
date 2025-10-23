#!/bin/bash
input=$1

while IFS= read -r line
do
    stringarray=($line)
    echo $line
    ./getDataInfo_numi_hack.py -v3 --format run:subrun:EA9CNT_wcut:tortgt_wcut --prescale -r ${stringarray[0]} -s ${stringarray[1]} >> pot_numi.txt
done < "$input"
