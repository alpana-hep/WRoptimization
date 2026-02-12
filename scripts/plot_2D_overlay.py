import ROOT
import sys, os
# Input ROOT files
signal_path = sys.argv[1] 
background_path = sys.argv[2] 

# Open files safely
if not os.path.exists(signal_path):
    raise FileNotFoundError(f" Signal file not found: {signal_path}")
if not os.path.exists(background_path):
    raise FileNotFoundError(f" Background file not found: {background_path}")

signal_file = ROOT.TFile.Open(signal_path, "READ")
background_file = ROOT.TFile.Open(background_path, "READ")
# Define regions
regions = ["wr_ee_boosted_sr", "wr_mumu_boosted_sr", "wr_ee_resolved_sr", "wr_mumu_resolved_sr"]

# Define histogram configuration dictionary
hist_configs = {
    "WrvsN":        {"xtitle": "M_{WR} [GeV]", "ytitle": "N", "xrange": (0, 8000), "yrange": (0, 10)},
    "WrvsMll":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    "WrvsMjj":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 4000)},
    "WrvspTjj":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    "WrvspTll":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    "WrvspTj1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1500)},
    "WrvspTl1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1000)},
    "NvspTl1":      {"xtitle": "N", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 10), "yrange": (0, 1000)},
    "pTl1vspTl2":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Subleading lepton p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1000)},
    "pTl1vspTj1":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1500)},
    "pTl1vsLSF":    {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1000), "yrange": (0, 1)},
    "pTj1vsLSF":    {"xtitle": "Leading jet p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1500), "yrange": (0, 1)},
    "dR_N_tightLept_vspTl1": {"xtitle": "ΔR(N, tight lepton)", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0,2), "yrange": (0, 1000)},
    "dR_N_tightLept_vspTj1": {"xtitle": "ΔR(N, tight lepton)", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0,1), "yrange": (0, 1500)},
    "dR_N_tightLept_vsLSF":  {"xtitle": "ΔR(N, tight lepton)", "ytitle": "LSF", "xrange": (0, 5), "yrange": (0, 2)},
}

# Loop over regions and histograms
for region in regions:
    for var, cfg in hist_configs.items():
        hist_name = f"{var}_{region}"

        # Get background and signal histograms
        directory = f"{region}"
        bkg_dir = background_file.Get(directory)
        sig_dir = signal_file.Get(directory)
        h_bkg = bkg_dir.Get(hist_name)
        h_sig = sig_dir.Get(hist_name)

        if not h_bkg or not h_sig:
            print(f"⚠️ Missing histogram: {hist_name}")
            continue
        h_bkg.Scale(59*1000)
        h_sig.Scale(59*1000)
        # Prepare canvas
        c = ROOT.TCanvas("c", "", 800, 700)
        h_bkg.SetStats(0)
        h_bkg.GetXaxis().SetTitle(cfg["xtitle"])
        h_bkg.GetYaxis().SetTitle(cfg["ytitle"])
        h_bkg.GetYaxis().SetTitleOffset(1.5)
        h_bkg.GetXaxis().SetTitleOffset(1.2)
        h_bkg.GetYaxis().SetLabelOffset(1.2)
        h_bkg.GetXaxis().SetRangeUser(*cfg["xrange"])
        h_bkg.GetYaxis().SetRangeUser(*cfg["yrange"])        
        h_bkg.SetTitle(f"{var} - {region}")

        # Draw background as 2D heatmap
        h_bkg.Draw("COLZ")

        # Overlay signal as red scatter points
        h_sig.SetMarkerColor(ROOT.kRed)
        h_sig.SetMarkerStyle(20)
        h_sig.SetMarkerSize(0.7)
        h_sig.Draw("SAME SCAT")

        # Legend
        legend = ROOT.TLegend(0.7, 0.75, 0.9, 0.9)
        legend.AddEntry(h_bkg, "Background", "f")
        legend.AddEntry(h_sig, "Signal", "p")
        legend.Draw()

        # Save plots
        c.SaveAs(f"plots/{hist_name}.png")

print("✅ All plots saved in 'plots/' directory.")
