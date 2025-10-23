import sys,os
for N in xrange(10):
    CMD = 'hadd -f prodgenie_bnb_nu_overlay_WCPF_WCreco2_0711_part2_%02i.root /pnfs/uboone/scratch/users/jjo/v08_00_00_44/prodgenie_bnb_nu_overlay_WCPF_WCreco2_0711/nueselect_part2/*%i/debug_*.root'%(N,N)
    os.system(CMD)
CMD = 'hadd -f prodgenie_bnb_nu_overlay_WCPF_WCreco2_0711_part2.root prodgenie_bnb_nu_overlay_WCPF_WCreco2_0711_part2_*.root'
os.system(CMD)
