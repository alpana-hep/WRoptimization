import ROOT
import sys, os, math, re
ROOT.gROOT.SetBatch(True)
ROOT.gStyle.SetOptStat(0)
ROOT.gErrorIgnoreLevel = ROOT.kWarning

ROOT.gStyle.SetOptStat(0)
os.makedirs("plots", exist_ok=True)

# Input ROOT files
signal_path = sys.argv[1]
background_path = sys.argv[2]

# Extract WR and N masses from signal filename
match = re.search(r"WR(\d+)_N(\d+)", os.path.basename(signal_path))
wr_mass = match.group(1) if match else "?"
n_mass = match.group(2) if match else "?"
mass_label = f"M_WR = {wr_mass} GeV, M_N = {n_mass} GeV"

# Open files safely
if not os.path.exists(signal_path):
    raise FileNotFoundError(f" Signal file not found: {signal_path}")
if not os.path.exists(background_path):
    raise FileNotFoundError(f" Background file not found: {background_path}")

signal_file = ROOT.TFile.Open(signal_path, "READ")
background_file = ROOT.TFile.Open(background_path, "READ")

regions = ["wr_ee_boosted_sr", "wr_mumu_boosted_sr", "wr_ee_resolved_sr", "wr_mumu_resolved_sr"]

hist_configs = {
    "WrvsN_mass":        {"xtitle": "M_{WR} [GeV]", "ytitle": "N", "xrange": (0, 8000), "yrange": (0, 8000)},
    "WrvsMll":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    # "WrvsMjj":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 4000)},
    # "WrvspTjj":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    # "WrvspTll":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
    # "WrvspTj1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1500)},
    # "WrvspTl1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1000)},
    # "NvspTl1":      {"xtitle": "N", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1000)},
    # "pTl1vspTl2":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Subleading lepton p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1000)},
    # "pTl1vspTj1":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1500)},
    # "pTl1vsLSF":    {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1000), "yrange": (0, 1)},
    # "pTj1vsLSF":    {"xtitle": "Leading jet p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1500), "yrange": (0, 1)},
}

for region in regions:
    for var, cfg in hist_configs.items():
        hist_name = f"{var}_{region}"
        bkg_dir = background_file.Get(region)
        sig_dir = signal_file.Get(region)
        h_bkg = bkg_dir.Get(hist_name) if bkg_dir else None
        h_sig = sig_dir.Get(hist_name) if sig_dir else None
        if not h_bkg or not h_sig:
            print(f" Missing histogram: {hist_name}")
            continue

        # Scale and rebin
        h_bkg.Scale(59*1000)
        h_sig.Scale(59*1000)
        h_bkg.Rebin2D(4)
        h_sig.Rebin2D(4)
        
        #--------------------------------------------
        # 1. Standard overlay (heatmap + points)
        #--------------------------------------------
        c1 = ROOT.TCanvas("c1", "", 800, 700)
        h_bkg.GetXaxis().SetTitle(cfg["xtitle"])
        h_bkg.GetYaxis().SetTitle(cfg["ytitle"])
        h_bkg.GetXaxis().SetRangeUser(*cfg["xrange"])
        h_bkg.GetYaxis().SetRangeUser(*cfg["yrange"])
        h_sig.GetXaxis().SetRangeUser(*cfg["xrange"])
        h_sig.GetYaxis().SetRangeUser(*cfg["yrange"])

        h_bkg.GetYaxis().SetTitleOffset(1.5)
        h_bkg.GetXaxis().SetTitleOffset(1.2)
        #h_bkg.GetYaxis().SetLabelOffset(1.)

        h_sig.GetYaxis().SetTitleOffset(1.5)
        h_sig.GetXaxis().SetTitleOffset(1.2)
        #h_sig.GetYaxis().SetLabelOffset(1.)
        h_sig.GetXaxis().SetTitle(cfg["xtitle"])
        h_sig.GetYaxis().SetTitle(cfg["ytitle"])
        
        
        h_bkg.SetTitle(f"{var} - {region}")
        h_bkg.Draw("COLZ")
        h_sig.SetMarkerColor(ROOT.kRed)
        h_sig.SetMarkerStyle(20)
        h_sig.SetMarkerSize(0.6)
        h_sig.Draw("SAME SCAT")

        leg = ROOT.TLegend(0.6, 0.72, 0.9, 0.9)
        leg.AddEntry(h_bkg, "Background", "f")
        leg.AddEntry(h_sig, "Signal", "p")
        #leg.AddEntry(0, mass_label, "")  # Add WR, N masses as text
        leg.Draw()
        c1.SaveAs(f"plots/{hist_name}_{wr_mass}_{n_mass}_overlay.png")

        #--------------------------------------------
        # # 2. Ratio plot (S/B)
        # #--------------------------------------------
        # h_ratio = h_sig.Clone(f"{hist_name}_ratio")
        # h_ratio.Divide(h_bkg)
        # c2 = ROOT.TCanvas("c2", "", 800, 700)
        # h_ratio.SetTitle(f"Signal / Background : {region}")
        # h_ratio.GetZaxis().SetTitle("S/B")
        # h_ratio.Draw("COLZ")

        # # Add WR,N legend
        # t1 = ROOT.TLatex()
        # t1.SetNDC()
        # t1.SetTextSize(0.035)
        # t1.DrawLatex(0.6, 0.92, mass_label)
        # c2.SaveAs(f"plots/{hist_name}_{wr_mass}_{n_mass}_ratio.png")

        #--------------------------------------------

        #--------------------------------------------
        # 4. Significance map (S/sqrt(S+B))
        #--------------------------------------------
        h_signif = h_sig.Clone(f"{hist_name}_signif")
        h_signif.Reset()
        # --- 2D Integrated (Cumulative) Significance Map ---

        nx = h_sig.GetNbinsX()
        ny = h_sig.GetNbinsY()

        # Prepare 2D arrays to hold cumulative sums
        cumS = [[0]*(ny+2) for _ in range(nx+2)]
        cumB = [[0]*(ny+2) for _ in range(nx+2)]
        
        # Build cumulative sums from upper-right corner â lower-left
        for ix in reversed(range(1, nx+1)):
            for iy in reversed(range(1, ny+1)):
                print(ix, iy,h_sig.GetBinContent(ix, iy), h_bkg.GetBinContent(ix, iy))
                cumS[ix][iy] = (
                    h_sig.GetBinContent(ix, iy)
                    + cumS[ix+1][iy]     # integrate in x
                    + cumS[ix][iy+1]     # integrate in y
                    - cumS[ix+1][iy+1]   # subtract double-count
                )
                
                cumB[ix][iy] = (
                    h_bkg.GetBinContent(ix, iy)
                    + cumB[ix+1][iy]
                    + cumB[ix][iy+1]
                    - cumB[ix+1][iy+1]
                )
                
        # Fill the significance histogram
        for ix in range(1, nx+1):
            for iy in range(1, ny+1):
                S_int = cumS[ix][iy]
                B_int = cumB[ix][iy]                
                denom = math.sqrt(B_int) + 2.5
                val = S_int / denom if denom > 0 else 0
                h_signif.SetBinContent(ix, iy, val)
                #print(val, S_int, B_int,denom)
        # --- Integrated (cumulative) significance ---
        # for ix in range(1, h_sig.GetNbinsX()+1):
        #     for iy in range(1, h_sig.GetNbinsY()+1):
        #         s = h_sig.GetBinContent(ix, iy)
        #         b = h_bkg.GetBinContent(ix, iy)
        #         val = s / math.sqrt(s + b) if (s + b) > 0 else 0
        #         h_signif.SetBinContent(ix, iy, val)

        # Single-panel significance plot
        c5 = ROOT.TCanvas("c5", "", 800, 700)
        h_signif.SetTitle(f"Significance S/sqrt(S+B): {var} - {region}")
        h_signif.GetZaxis().SetTitle("S/sqrt(S+B)")
        h_signif.GetXaxis().SetTitle(cfg["xtitle"])
        h_signif.GetYaxis().SetTitle(cfg["ytitle"])
        h_signif.GetXaxis().SetRangeUser(*cfg["xrange"])
        h_signif.GetYaxis().SetRangeUser(*cfg["yrange"])
        h_signif.GetZaxis().SetRangeUser(400)
        h_signif.Draw("COLZ")
        t2 = ROOT.TLatex()
        t2.SetNDC()
        t2.SetTextSize(0.035)
        t2.DrawLatex(0.6, 0.92, mass_label)
        c5.SaveAs(f"plots/{hist_name}_{wr_mass}_{n_mass}_significance.png")

        #--------------------------------------------
        # 5. Three-panel comparison (bkg, sig, signif)
        #--------------------------------------------
        c6 = ROOT.TCanvas("c6", "", 1800, 600)
        c6.Divide(3, 1, 0.01, 0.01)
        for i in range(1, 4):
            pad = c6.cd(i)
            pad.SetRightMargin(0.12)
            pad.SetLeftMargin(0.12)
            pad.SetBottomMargin(0.12)

        c6.cd(1)
        h_bkg.SetTitle("Background")
        h_bkg.Draw("COLZ")

        c6.cd(2)
        h_sig.SetTitle("Signal")
        h_sig.Draw("COLZ")

        c6.cd(3)
        h_signif.SetTitle("Significance")
        h_signif.Draw("COLZZ")  # 'Z' twice ensures z-axis drawn
        c6.SaveAs(f"plots/{hist_name}_{wr_mass}_{n_mass}_3panel.png")

print(" All plots saved in 'plots/' directory.")


# import ROOT
# import sys, os, math
# #ROOT.gROOT.SetBatch(True)

# ROOT.gStyle.SetOptStat(0)
# os.makedirs("plots", exist_ok=True)

# # Input ROOT files
# signal_path = sys.argv[1]
# background_path = sys.argv[2]

# # Open files safely
# if not os.path.exists(signal_path):
#     raise FileNotFoundError(f" Signal file not found: {signal_path}")
# if not os.path.exists(background_path):
#     raise FileNotFoundError(f" Background file not found: {background_path}")

# signal_file = ROOT.TFile.Open(signal_path, "READ")
# background_file = ROOT.TFile.Open(background_path, "READ")

# # Define regions
# regions = ["wr_ee_boosted_sr", "wr_mumu_boosted_sr", "wr_ee_resolved_sr", "wr_mumu_resolved_sr"]

# # Define histogram configuration dictionary
# hist_configs = {
#     "WrvsN":        {"xtitle": "M_{WR} [GeV]", "ytitle": "N", "xrange": (0, 8000), "yrange": (0, 10)},
#     "WrvsMll":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
#     "WrvsMjj":      {"xtitle": "M_{WR} [GeV]", "ytitle": "M_{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 4000)},
#     "WrvspTjj":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{jj} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
#     "WrvspTll":     {"xtitle": "M_{WR} [GeV]", "ytitle": "p_{T}^{ll} [GeV]", "xrange": (0, 8000), "yrange": (0, 2000)},
#     "WrvspTj1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1500)},
#     "WrvspTl1":     {"xtitle": "M_{WR} [GeV]", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 8000), "yrange": (0, 1000)},
#     "NvspTl1":      {"xtitle": "N", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0, 10), "yrange": (0, 1000)},
#     "pTl1vspTl2":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Subleading lepton p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1000)},
#     "pTl1vspTj1":   {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0, 1000), "yrange": (0, 1500)},
#     "pTl1vsLSF":    {"xtitle": "Leading lepton p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1000), "yrange": (0, 1)},
#     "pTj1vsLSF":    {"xtitle": "Leading jet p_{T} [GeV]", "ytitle": "LSF", "xrange": (0, 1500), "yrange": (0, 1)},
#     # "dR_N_tightLept_vspTl1": {"xtitle": "ΔR(N, tight lepton)", "ytitle": "Leading lepton p_{T} [GeV]", "xrange": (0,2), "yrange": (0, 1000)},
#     # "dR_N_tightLept_vspTj1": {"xtitle": "ΔR(N, tight lepton)", "ytitle": "Leading jet p_{T} [GeV]", "xrange": (0,1), "yrange": (0, 1500)},
#     # "dR_N_tightLept_vsLSF":  {"xtitle": "ΔR(N, tight lepton)", "ytitle": "LSF", "xrange": (0, 5), "yrange": (0, 2)},
# }

# # Loop over regions and histograms
# for region in regions:
#     for var, cfg in hist_configs.items():
#         hist_name = f"{var}_{region}"
#         bkg_dir = background_file.Get(region)
#         sig_dir = signal_file.Get(region)
#         h_bkg = bkg_dir.Get(hist_name) if bkg_dir else None
#         h_sig = sig_dir.Get(hist_name) if sig_dir else None
#         if not h_bkg or not h_sig:
#             print(f"⚠️ Missing histogram: {hist_name}")
#             continue

#         # Scale if needed
#         h_bkg.Scale(59*1000)
#         h_sig.Scale(59*1000)
#         h_bkg.Rebin2D(4)
#         h_sig.Rebin2D(4)
#         #--------------------------------------------
#         # 1. Standard overlay (heatmap + points)
#         #--------------------------------------------
#         c1 = ROOT.TCanvas("c1", "", 800, 700)
#         h_bkg.GetXaxis().SetTitle(cfg["xtitle"])
#         h_bkg.GetYaxis().SetTitle(cfg["ytitle"])
#         h_bkg.GetXaxis().SetRangeUser(*cfg["xrange"])
#         h_bkg.GetYaxis().SetRangeUser(*cfg["yrange"])
#         h_bkg.SetTitle(f"{var} - {region}")
#         h_bkg.Draw("COLZ")
#         h_sig.SetMarkerColor(ROOT.kRed)
#         h_sig.SetMarkerStyle(20)
#         h_sig.SetMarkerSize(0.6)
#         h_sig.Draw("SAME SCAT")
#         leg = ROOT.TLegend(0.7, 0.75, 0.9, 0.9)
#         leg.AddEntry(h_bkg, "Background", "f")
#         leg.AddEntry(h_sig, "Signal", "p")
#         leg.Draw()
#         c1.SaveAs(f"plots/{hist_name}_overlay.png")

#         #--------------------------------------------
#         # 2. Ratio plot (S/B)
#         #--------------------------------------------
#         h_ratio = h_sig.Clone(f"{hist_name}_ratio")
#         h_ratio.Divide(h_bkg)
#         c2 = ROOT.TCanvas("c2", "", 800, 700)
#         h_ratio.SetTitle(f"Signal / Background : {region}")
#         h_ratio.GetZaxis().SetTitle("S/B")
#         h_ratio.Draw("COLZ")
#         c2.SaveAs(f"plots/{hist_name}_ratio.png")

#         #--------------------------------------------
#         # 3. Profile overlay (ProfileX)
#         #--------------------------------------------
#         prof_bkg = h_bkg.ProfileY()
#         prof_sig = h_sig.ProfileY()
#         c3 = ROOT.TCanvas("c3", "", 800, 700)
#         prof_bkg.SetLineColor(ROOT.kBlue)
#         prof_bkg.SetLineWidth(2)
#         prof_sig.SetLineColor(ROOT.kRed)
#         prof_sig.SetLineWidth(2)
#         prof_bkg.SetTitle(f"ProfileX : {var} - {region}")
#         # prof_bkg.Draw("hist")
#         # prof_sig.Draw("SAME")
#         # prof_bkg = h_bkg.ProfileX()
#         # prof_sig = h_sig.ProfileX()
#         # prof_bkg.SetLineColor(ROOT.kBlue+1)
#         # prof_bkg.SetLineWidth(2)
#         # prof_bkg.SetLineStyle(3)
#         # prof_sig.SetLineColor(ROOT.kRed+1)
#         # prof_sig.SetLineWidth(2)
#         # prof_sig.SetLineStyle(3)
#         # prof_sig.Draw("SAME")
#         # prof_bkg.Draw("SAME")


#         # leg2 = ROOT.TLegend(0.7, 0.8, 0.9, 0.9)
#         # leg2.AddEntry(prof_bkg, "Background", "l")
#         # leg2.AddEntry(prof_sig, "Signal", "l")
#         # leg2.Draw()
#         # c3.SaveAs(f"plots/{hist_name}_profile.png")

#         #--------------------------------------------
#         # 4. Contour overlay (Signal contours)
#         #--------------------------------------------
#         # c4 = ROOT.TCanvas("c4", "", 800, 700)
#         # h_bkg.Draw("COLZ")
#         # h_sig.SetLineColor(ROOT.kRed)
#         # h_sig.SetLineWidth(2)
#         # h_sig.SetContour(8)
#         # h_sig.Draw("CONT3 SAME")
#         # c4.SaveAs(f"plots/{hist_name}_contour.png")
        
#         #--------------------------------------------
#         # 5. Significance map (S/sqrt(S+B))
#         #--------------------------------------------
#         h_signif = h_sig.Clone(f"{hist_name}_signif")
#         h_signif.Reset()
#         for ix in range(1, h_sig.GetNbinsX()+1):
#             for iy in range(1, h_sig.GetNbinsY()+1):
#                 s = h_sig.GetBinContent(ix, iy)
#                 b = h_bkg.GetBinContent(ix, iy)
#                 val = s / math.sqrt(s + b) if (s + b) > 0 else 0
#                 h_signif.SetBinContent(ix, iy, val)

#         # single-panel significance plot
#         c5 = ROOT.TCanvas("c5", "", 800, 700)
#         h_signif.SetTitle(f"Significance S/sqrt(S+B): {var} - {region}")
#         h_signif.GetZaxis().SetTitle("S/sqrt(S+B)")
#         h_signif.Draw("COLZ")
#         c5.SaveAs(f"plots/{hist_name}_significance.png")

#         # three-panel comparison (bkg, sig, signif)
#         c6 = ROOT.TCanvas("c6", "", 1800, 600)
#         c6.Divide(3,1)
#         c6.cd(1); h_bkg.Draw("COLZ") 
#         c6.cd(2); h_sig.Draw("COLZ")
#         c6.cd(3); h_signif.Draw("COLZ")
#         c6.SaveAs(f"plots/{hist_name}_3panel.png")

# print("\n✅ All plots saved in 'plots/' directory.")
