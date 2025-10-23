#!/bin/bash

reco1d5=*Run*root
nusel=nusel*root

for dir in /pnfs/uboone/scratch/users/jjo/v08_00_00_51/wcp_reco1d5_numi_overlay_run1/port/reco/*/
do
    dir=${dir%*/}
    #nFile=`ls $dir|wc -l`
    #if [ $nFile != 2 ]
    
    if compgen -G "${dir}/*Run*root" > /dev/null && compgen -G "${dir}/nusel*root" > /dev/null;
    then
	ls $dir/*Run*root >> wcp_reco1d5_numi_overlay_run1_reco1d5.list
	ls $dir/*Run*root >> wcp_reco1d5_numi_overlay_run1_nusel.list
    fi
done
