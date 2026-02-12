# WRoptimization
This repository contains the setup to optimizing event selection in WR analysis

Analyzer scripts are under src/ and bin/ directories

scripts/ directory contains all analysis done with histograms obtained from event analyzer step

### Stack of background and overlaid signal
```
cd scripts
root -b -q 'StackPlots_multifile.C("Results","WR","2000")'
root -b -q 'StackPlots_multifile.C("Results","WR","4000")'
root -b -q 'StackPlots_multifile.C("Results","WR","6000")'
root -b -q 'StackPlots_multifile.C("Results","WR","8000")'
root -b -q 'StackPlots_multifile.C("Results","NR","100")'
root -b -q 'StackPlots_multifile.C("Results","NR","700")'
root -b -q 'StackPlots_multifile.C("Results","NR","1100")'


python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR2000_N300.root WRAnalyzer_allbkg.root

python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR2000_N1700.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR4000_N300.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR4000_N1700.root WRAnalyzer_allbkg.root


python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR6000_N500.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR6000_N5700.root WRAnalyzer_allbkg.root

python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR8000_N500.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR8000_N7700.root WRAnalyzer_allbkg.root


```
With significance
```
root -b -q 'StackPlots_multifile.C("Results","WR","2000")'
root -b -q 'StackPlots_multifile.C("Results","WR","4000")'
root -b -q 'StackPlots_multifile.C("Results","WR","6000")'
root -b -q 'StackPlots_multifile.C("Results","WR","8000")'
root -b -q 'StackPlots_multifile.C("Results","NR","100")'
root -b -q 'StackPlots_multifile.C("Results","NR","700")'
root -b -q 'StackPlots_multifile.C("Results","NR","1100")'


python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR2000_N300.root WRAnalyzer_allbkg.root

python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR2000_N1700.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR4000_N300.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR4000_N1700.root WRAnalyzer_allbkg.root


python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR6000_N500.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR6000_N5700.root WRAnalyzer_allbkg.root

python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR8000_N500.root WRAnalyzer_allbkg.root
python3 v1_plot_overlay_2d.py WRAnalyzer_signal_WR8000_N7700.root WRAnalyzer_allbkg.root

```
One D graph projection
```
root -b -q 'oneDPlots_multifile.C("VaryEff/Boosted","boosted","boosted","4000","WR","Bin Index","boosted_ptJet_varyEff_2sigma_4000.root",0.6,350,0,0,"varyEff_boosted_2sigma_woFailFit","vary",2)'
root -b -q 'oneDPlots_multifile.C("VaryEff/Resolved","resolved","resolved","4000","WR","Bin Index","resolved_ptJet_varyEff_2sigma_4000.root",0.6,350,0,0,"varyEff_resolved_2sigma_woFailFit","vary",2)'

root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_1sigma.root",0.2,350,0,0,"varyEff_boosted_1sigma","vary",1)'
root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_1sigma.root",0.08,350,0,0,"varyEff_resolved_1sigma","vary",1)'
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_4sigma.root",0.2,350,0,0,"varyEff_boosted_4sigma","vary",4)'
root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_4sigma.root",0.08,350,0,0,"varyEff_resolved_4sigma","vary",4)'
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted","2000","WR","Bin Index","boosted_ptJet_varyEff_5sigma.root",0.2,350,0,0,"varyEff_boosted_5sigma","vary",5)'
root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved","2000","WR","Bin Index","resolved_ptJet_varyEff_5sigma.root",0.08,350,0,0,"varyEff_resolved_5sigma","vary",5)'

```

For other scans
```
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted_ak8","2000","WR","Bin Index","boosted_ak8_trueEff.root",0.15,350,0,0,"trueEff_boosted_ak8","true",2)'
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted_ak8","2000","WR","Bin Index","boosted_ak8_varyEff.root",0.3,350,0,0,"varyEff_boosted_ak8","vary_2sigma",2)'
root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved_minv","2000","WR","Bin Index","resolved_minv_varyEff_2sigma.root",0.08,350,0,200,"varyEff_resolved_minv_200to350","vary_2sigma",2)'
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted_minv","2000","WR","Bin Index","boosted_minv_varyEff_2sigma.root",0.3,350,0,200,"varyEff_boosted_minv_200to350","vary_2sigma",2)'
root -b -q 'oneDPlots_multifile.C("Results","resolved","resolved_mll","2000","WR","Bin Index","resolved_mll_varyEff_2sigma.root",0.1,350,0,0,"varyEff_resolved_mll","vary_2sigma",2)'
root -b -q 'oneDPlots_multifile.C("Results","boosted","boosted_mll","2000","WR","Bin Index","boosted_mll_varyEff_2sigma.root",0.3,350,0,0,"varyEff_boosted_mll","vary_2sigma",2)'

```
2D projection
```
root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N100","VaryEff/Boosted","AK8_WR2000_N100","(2000,100)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N100","VaryEff/Resolved","AK4_WR2000_N100","(2000,100)")'
root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N100","TrueEff/Boosted","AK8_WR2000_N100","(2000,100)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N100","TrueEff/Resolved","AK4_WR2000_N100","(2000,100)")'

root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N500","VaryEff/Boosted","AK8_WR2000_N500","(2000,500)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N500","VaryEff/Resolved","AK4_WR2000_N500","(2000,500)")'
root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N500","TrueEff/Boosted","AK8_WR2000_N500","(2000,500)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N500","TrueEff/Resolved","AK4_WR2000_N500","(2000,500)")'

root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N900","VaryEff/Boosted","AK8_WR2000_N900","(2000,900)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N900","VaryEff/Resolved","AK4_WR2000_N900","(2000,900)")'
root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N900","TrueEff/Boosted","AK8_WR2000_N900","(2000,900)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N900","TrueEff/Resolved","AK4_WR2000_N900","(2000,900)")'

root -b -q 'Slice3Dto2D.C("boosted_3d_varyEff.root","h3_sig_WR2000_N1700","VaryEff/Boosted","AK8_WR2000_N1700","(2000,1700)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_varyEff.root","h3_sig_WR2000_N1700","VaryEff/Resolved","AK4_WR2000_N1700","(2000,1700)")'
root -b -q 'Slice3Dto2D.C("boosted_3d_trueEff.root","h3_sig_WR2000_N1700","TrueEff/Boosted","AK8_WR2000_N1700","(2000,1700)")'
root -b -q 'Slice3Dto2D.C("resolved_3d_trueEff.root","h3_sig_WR2000_N1700","TrueEff/Resolved","AK4_WR2000_N1700","(2000,1700)")'


```




Paralle coordinated plots
```
 python3 v2_parallel_coordinates.py optimization_scan_varyEff_boosted_2sigma_woFailFit.csv "AK8 Jet pT [GeV]" Boosted
```