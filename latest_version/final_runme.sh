# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","1800","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_1800.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","3000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_3000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","2400","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_2400.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","3200","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_3200.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","2000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_2000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'

# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","4000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_4000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 2)'




       
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","1800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_1800.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","3000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_3000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","2400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_2400.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","3200","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_3200.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'
# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","2000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_2000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'

# root -b -q 'Test_oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","4000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_4000.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18", 0)'



# python3 fit_mass_distributions_save.py --dir ./Run3/2024/RunIII2024Summer24/ --hist wr_ee_resolved_sr_baseline_leppt20_subleppt20_ak4jet20/mass_fourobject_wr_ee_resolved_sr_baseline_leppt20_subleppt20_ak4jet20 --out Run3_ee_resolved_leppt20_subleppt20_ak4jet20.txt
# python3 fit_mass_distributions_save.py --dir ./Run3/2024/RunIII2024Summer24/ --hist wr_ee_boosted_sr_baseline_leppt20_subleppt20_ak8jet175/mass_twoobject_wr_ee_boosted_sr_baseline_leppt20_subleppt20_ak8jet175 --out Run3_ee_boosted_leppt20_subleppt20_ak8jet175.txt
# python3 fit_mass_distributions_save.py --dir ./Run3/2024/RunIII2024Summer24/ --hist wr_mumu_boosted_sr_baseline_leppt20_subleppt20_ak8jet175/mass_twoobject_wr_mumu_boosted_sr_baseline_leppt20_subleppt20_ak8jet175 --out Run3_mumu_boosted_leppt20_subleppt20_ak8jet175.txt
# python3 fit_mass_distributions_save.py --dir ./Run3/2024/RunIII2024Summer24/ --hist wr_mumu_resolved_sr_baseline_leppt20_subleppt20_ak4jet20/mass_fourobject_wr_mumu_resolved_sr_baseline_leppt20_subleppt20_ak4jet20 --out Run3_mumu_resolved_leppt20_subleppt20_ak4jet20.txt

# mv fit_plots/*boosted* fit_plots/Boosted/
# mv fit_plots/*resolved* fit_plots/Resolved/



# python3 fit_mass_distributions_save.py --dir ./RunII/2018/RunIISummer20UL18/ --hist wr_ee_resolved_sr_baseline_leppt20_subleppt20_ak4jet20/mass_fourobject_wr_ee_resolved_sr_baseline_leppt20_subleppt20_ak4jet20 --out Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt
# python3 fit_mass_distributions_save.py --dir ./RunII/2018/RunIISummer20UL18/ --hist wr_ee_boosted_sr_baseline_leppt20_subleppt20_ak8jet175/mass_twoobject_wr_ee_boosted_sr_baseline_leppt20_subleppt20_ak8jet175 --out Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt
# python3 fit_mass_distributions_save.py --dir ./RunII/2018/RunIISummer20UL18/ --hist wr_mumu_boosted_sr_baseline_leppt20_subleppt20_ak8jet175/mass_twoobject_wr_mumu_boosted_sr_baseline_leppt20_subleppt20_ak8jet175 --out Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt
# python3 fit_mass_distributions_save.py --dir ./RunII/2018/RunIISummer20UL18/ --hist wr_mumu_resolved_sr_baseline_leppt20_subleppt20_ak4jet20/mass_fourobject_wr_mumu_resolved_sr_baseline_leppt20_subleppt20_ak4jet20 --out Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt

# mv fit_plots/*boosted* fit_plots/13TeV/Boosted/
# mv fit_plots/*resolved* fit_plots/13TeV/Resolved/


# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","2000","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_2000.root",0.3,350,0,0,"v aryEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","2000","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_2000.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","2000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'

#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","2000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'




# ##root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","1800","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_1800_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","1800","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_1800_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'

#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","1800","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_1800_doubleExp.root",2000,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","1800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_1800_doubleExp.root",2000,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'



# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","2400","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_2400_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","2400","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_2400_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","2400","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_2400_doubleExp.root",1000,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","2400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_2400_doubleExp.root",1000,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'



# # # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","2800","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_2800_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","2800","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_2800_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","2800","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_2800_doubleExp.root",500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","2800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_2800_doubleExp.root",500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'




# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","3000","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_3000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","3000","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_3000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","3000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","3000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'




# # ###root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","3200","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_3200_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","3200","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_3200_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","3200","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_3200_doubleExp.root",150,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","3200","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_3200_doubleExp.root",150,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","3600","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_3600_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","3600","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_3600_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","3600","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_3600_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","3600","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_3600_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'





# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","4000","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_4000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","4000","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_4000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


#root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","4000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_4000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
#root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","4000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_4000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'



# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","4400","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_4400_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","4400","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_4400_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","4400","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_4400_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","4400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_4400_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","5000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_5000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","5000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_5000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# # # #root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","ee_resolved","6000","WR","Bin Index","ee_resolved_leadpt_subleadpT_JetpT_2sigma_6000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "Run3/2024/RunIII2024Summer24")'
# # # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","ee_boosted","6000","WR","Bin Index","ee_boosted_leadpt_subleadpT_JetpT_2sigma_6000_doubleExp.root",0.3,350,0,0,"varyEff","",2,"Run2_ee_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "Run3/2024/RunIII2024Summer24")'


# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","mumu_resolved","6000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_JetpT_2sigma_6000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","mumu_boosted","6000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_JetpT_2sigma_6000_doubleExp.root",100,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots", "RunII/2018/RunIISummer20UL18")'


# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","2000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","2000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","1800","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_1800_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","1800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_1800_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","3000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","3000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","3200","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_3200_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","3200","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3200_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","4000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_4000_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","4000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4000_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_Mll","resolved","mumu_resolved_mll","4400","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_4400_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Mll","boosted","mumu_boosted_mll","4400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4400_doubleExp.ro# ot",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'



# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","2000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","2000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","1800","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_1800_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","1800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_1800_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","3000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","3000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","3200","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_3200_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","3200","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3200_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","4000","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_4000_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","4000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4000_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved_AK4_Mll","resolved","mumu_boosted_ak4svsMll","4400","WR","Bin Index","mumu_resolved_leadpt_subleadpT_Mll_2sigma_4400_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# root -b -q 'oneDPlots_multifile.C("VaryEff/Mumu_Boosted_Ak8svsMll","boosted","mumu_boosted_ak8svsMll","4400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4400_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'






# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","2000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_2000_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","1800","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_1800_doubleExp.root",1500,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","3000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3000_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","3200","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_3200_doubleExp.root",200,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","4000","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4000_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'
# # # root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted_Ak8","boosted","mumu_boosted_ak8","4400","WR","Bin Index","mumu_boosted_leadpt_subleadpT_Mll_2sigma_4400_doubleExp.root",50,350,0,0,"varyEff","",2,"Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt","Run2","FitPlots_Mll", "RunII/2018/RunIISummer20UL18")'

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10" 
# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"


# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_2000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"


# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_3000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"


# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_4000_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric total_bkg -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"


# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"
# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"

# python3 plot_optimization_latest_v1.py --metric Totalbkg_err -i optimization_scan_varyEff_1800_mumu_boosted_ak8_expplusxsquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t AK8pT_lSF_msD -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (LSF, AK8 pT, MSD)" --xlabel "LSF*10"




# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"


# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"


python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_2000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT" --skip_N 600

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_2000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll  -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_1800_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_1800_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_3000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_3000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_4000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_4000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"


# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"


# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"


python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_2000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT" --skip_N 600

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_2000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll  -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_1800_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_1800_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_3000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_3000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_4000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_4000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg min --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"



# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK4 pT, Sublead pT)" --xlabel "AK4 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Jet -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, AK8 pT, Sublead pT)" --xlabel "AK8 Jet pT"


# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll" --skip_N 600

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_boosted_mll_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_boosted_mll_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_resolved_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_3000_mumu_boosted_mll_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_resolved_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_4000_mumu_boosted_mll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t leadpT_Mll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (lead pT, Mll, Sublead pT)" --xlabel "Mll"


python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_2000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT" --skip_N 600

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_2000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 2000 --top_frac 0.40 -t Ak4vsMll  -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_1800_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization_JetvsMll.py -i optimization_scan_varyEff_1800_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 1800 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_3000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization__JetvsMll.py -i optimization_scan_varyEff_3000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 3000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"

python3 plot_optimization_resolved_JetvsMll.py -i optimization_scan_varyEff_4000_resolved_ak4svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c resolved -o VaryEff/Resolved_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK4 pT)" --xlabel "AK4 Jet pT"

python3 plot_optimization__JetvsMll.py -i optimization_scan_varyEff_4000_mumu_boosted_AK8svsMll_Expplussquare_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t Ak4vsMll -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg mean --title "Optimization Scan : (Mll, AK8 pT)" --xlabel "AK8 Jet pT"




# python3 plot_optimization_latest_v1.py -i optimization_scan_varyEff_4000_mumu_boosted_AK8svsMll_expPlus_xSquare.csv -w 4000 --top_frac 0.40 -t boosted -c boosted -o VaryEff/Boosted_withexpxplus_xsquare --agg max --title "Optimization Scan : showing top 40%" --xlabel "AK8 Jet pT"

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_expPlus_xSquare.csv     --metric "Totalbkg_err"     --agg min     --filter_order lowest     --top_frac 0.4     --zlabel "Minimum Background Uncertainties" --xlabel "AK4 Jet pT"  -t resolved -c resolved -o VaryEff/Resolved_withexpxplus_xsquare
# python3 plot_optimization_v2.py -i optimization_scan_varyEff_1800_mumu_resolved_expPlus_xSquare.csv     --metric "total_bkg"     --agg min     --filter_order lowest     --top_frac 0.4     --zlabel "Minimum Background Uncertainties" --xlabel "AK4 Jet pT"  -t resolved -c resolved -o VaryEff/Resolved_withexpxplus_xsquare

# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_expPlus_xSquare.csv     --metric "Totalbkg_err"     --agg max     --filter_order lowest     --top_frac 0.4     --zlabel "Minimum Background Uncertainties" --xlabel "AK4 Jet pT"  -t resolved -c resolved -o VaryEff/Resolved_withexpxplus_xsquare
# python3 plot_optimization_v2.py -i optimization_scan_varyEff_2000_mumu_resolved_expPlus_xSquare.csv     --metric "total_bkg"     --agg max     --filter_order lowest     --top_frac 0.4     --zlabel "Minimum Background Uncertainties" --xlabel "AK4 Jet pT"  -t resolved -c resolved -o VaryEff/Resolved_withexpxplus_xsquare
