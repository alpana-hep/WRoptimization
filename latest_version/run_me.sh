#python3 overlay_graphs.py genEff_resolved_ptJet_varyEff_2sigma.root resolved_ptJet_varyEff_2sigma_2000.root 2TeV 500,900,1700

# root -b 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig","TrueEff/Resolved")'
# root -b 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig","TrueEff/Boosted")'
# root -b 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig","VaryEff/Boosted")'
# root -b 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig","VaryEff/Resolved")'
# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","M_{lj}","boosted_3d_varyEff.root")' 
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","M_{lj}","resolved_3d_varyEff.root")' 
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","M_{lj}","resolved_3d_trueEff.root")' 
# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","M_{lj}","boosted_3d_trueEff.root")' 
# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_trueEff.root",0.2,350,0,0,"trueEff_boosted","true",2)'
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_trueEff.root",0.08,350,0,0,"trueEff_resolved","true",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_2sigma.root",0.2,350,0,0,"varyEff_boosted_2sigma_woFailFit","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_2sigma.root",0.08,350,0,0,"varyEff_resolved_2sigma_woFailFit","vary",2)'

# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","4000","WR","Bin Index","boosted_ptJet_varyEff_2sigma_4000.root",0.6,350,0,0,"varyEff_boosted_2sigma_woFailFit","vary",2)'
root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","4000","WR","Bin Index","gen_resolved_ptJet_varyEff_2sigma_4000.root",0.6,350,0,0,"varyEff_resolved_2sigma_woFailFit","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_2sigma.root",0.2,80,0,0,"varyEff_boosted_2sigma_0to80","vary",2)'
root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","2000","WR","Bin Index","genEff_resolved_ptJet_varyEff_2sigma.root",0.08,80,0,0,"varyEff_resolved_2sigma_0to80","vary",2)'

# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_2sigma.root",0.2,150,0,80,"varyEff_boosted_2sigma_80to150","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_2sigma.root",0.08,150,0,80,"varyEff_resolved_2sigma_80to150","vary",2)'

# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_2sigma.root",0.2,250,0,150,"varyEff_boosted_2sigma_150to250","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_2sigma.root",0.08,250,0,150,"varyEff_resolved_2sigma_150to250","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_2sigma.root",0.2,350,0,250,"varyEff_boosted_2sigma_250to350","vary",2)'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_2sigma.root",0.08,350,0,250,"varyEff_resolved_2sigma_250to350","vary",2)'

# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_1sigma.root",0.2,350,0,0,"varyEff_boosted_1sigma","vary",1)'
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_1sigma.root",0.08,350,0,0,"varyEff_resolved_1sigma","vary",1)'
# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_4sigma.root",0.2,350,0,0,"varyEff_boosted_4sigma","vary",4)'
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_4sigma.root",0.08,350,0,0,"varyEff_resolved_4sigma","vary",4)'
# root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_5sigma.root",0.2,350,0,0,"varyEff_boosted_5sigma","vary",5)'
# root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_5sigma.root",0.08,350,0,0,"varyEff_resolved_5sigma","vary",5)'




# root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N100","VaryEff/Boosted","AK8_WR2000_N100","(2000,100)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N100","VaryEff/Resolved","AK4_WR2000_N100","(2000,100)")'
# root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N100","TrueEff/Boosted","AK8_WR2000_N100","(2000,100)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N100","TrueEff/Resolved","AK4_WR2000_N100","(2000,100)")'

# root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N500","VaryEff/Boosted","AK8_WR2000_N500","(2000,500)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N500","VaryEff/Resolved","AK4_WR2000_N500","(2000,500)")'
# root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N500","TrueEff/Boosted","AK8_WR2000_N500","(2000,500)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N500","TrueEff/Resolved","AK4_WR2000_N500","(2000,500)")'

# root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N900","VaryEff/Boosted","AK8_WR2000_N900","(2000,900)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N900","VaryEff/Resolved","AK4_WR2000_N900","(2000,900)")'
# root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N900","TrueEff/Boosted","AK8_WR2000_N900","(2000,900)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N900","TrueEff/Resolved","AK4_WR2000_N900","(2000,900)")'

# root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N1700","VaryEff/Boosted","AK8_WR2000_N1700","(2000,1700)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N1700","VaryEff/Resolved","AK4_WR2000_N1700","(2000,1700)")'
# root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N1700","TrueEff/Boosted","AK8_WR2000_N1700","(2000,1700)")'
# root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N1700","TrueEff/Resolved","AK4_WR2000_N1700","(2000,1700)")'




# python3 v2_parallel_coordinates.py optimization_scan_varyEff_boosted_2sigma_woFailFit.csv "AK8 Jet pT [GeV]" Boosted
# python3 v2_parallel_coordinates.py optimization_scan_varyEff_resolved_2sigma_woFailFit.csv "AK4 Jet pT [GeV]" Resolved



# python3 avg_graph.py optimization_scan_varyEff_resolved_2sigma_2000_0to80.csv 100 "(lead, sublead lepton pT, AK4 Jet pT)" Resolved withAK4jetpt_1D_WR_2000
# python3 v1avg_graph.py optimization_scan_varyEff_resolved_2sigma_2000_0to80.csv 100 "AK4 Jet pT" Resolved withAK4jetpt_WR_2000

# python3 avg_graph.py optimization_scan_varyEff_boosted_2sigma_2000_0to80.csv 1700 "(lead, sublead lepton pT, AK8 Jet pT)" Boosted withAK8jetpt_1D_WR_2000
# python3 v1avg_graph.py optimization_scan_varyEff_boosted_2sigma_2000_0to80.csv 1700 "AK4 Jet pT" Boosted withAK8jetpt_WR_2000


# python3 avg_graph.py optimization_scan_varyEff_resolved_2sigma_woFailFit_4000.csv 300 "(lead, sublead lepton pT, AK4 Jet pT)" Resolved withAK4jetpt_1D_WR_4000
# python3 v1avg_graph.py optimization_scan_varyEff_resolved_2sigma_woFailFit_4000.csv 300 "AK4 Jet pT" Resolved withAK4jetpt_WR_4000

# python3 avg_graph.py optimization_scan_varyEff_boosted_2sigma_woFailFit_4000.csv 3300 "(lead, sublead lepton pT, AK8 Jet pT)" Boosted withAK8jetpt_1D_WR_4000
# python3 v1avg_graph.py optimization_scan_varyEff_boosted_2sigma_woFailFit_4000.csv 3300 "AK4 Jet pT" Boosted withAK8jetpt_WR_4000

