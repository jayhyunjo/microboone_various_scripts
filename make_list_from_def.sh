#!/bin/bash

defname=$1
nFiles=$2

while IFS= read -r line;
do
    echo $line
    filelocation="$(samweb locate-file ${line})"
    filelocation="$(echo $filelocation|sed 's/^........//'|sed 's/.\{17\}$//')"
    #filelocation="$(echo $filelocation|sed 's/^..........................................................................................................................................//')"
    filelocation="${filelocation%%(*}"  
    filelocation="${filelocation}" 
    echo $filelocation
    fullpath="${filelocation}${line}"
    echo $fullpath
    echo $fullpath>>$defname.list
done < <(samweb list-files "defname:$defname with limit $nFiles")


