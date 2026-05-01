import ROOT
import sys
import os
from ctypes import c_double
def scale_graph(graph, scale_factor):
    """
    Scales the Y values and Y errors of a TGraph by a constant factor.
    """
    n = graph.GetN()
    for i in range(n):
        x = c_double(0)
        y = c_double(0)
        graph.GetPoint(i, x, y)
        
        # Scale the Y value
        graph.SetPoint(i, x.value, y.value * scale_factor)
        
        # Scale the Y error (if any)
        ey = graph.GetErrorY(i)
        ex = graph.GetErrorX(i)
        graph.SetPointError(i, ex, ey * scale_factor)
def make_ratio_graph(gr_num, gr_den):
    """
    Creates ratio graph = gr_num / gr_den
    Assumes same number of points and same X ordering.
    """
    n = gr_num.GetN()
    ratio = ROOT.TGraphErrors(n)

    for i in range(n):
        x_num = c_double(0)
        y_num = c_double(0)
        x_den = c_double(0)
        y_den = c_double(0)

        # x_num = 0.0
        # y_num = 0.0
        gr_num.GetPoint(i, x_num, y_num)

        # x_den = 0.0
        # y_den = 0.0
        gr_den.GetPoint(i, x_den, y_den)

        if y_den != 0 and y_num.value != 0:
            r = y_num.value / y_den.value if y_den.value != 0 else 0.0
            #r = y_num / y_den
            ratio.SetPoint(i, x_num, r)

            # simple relative error propagation
            ey_num = gr_num.GetErrorY(i)
            ey_den = gr_den.GetErrorY(i)

            rel_err = 0
            if y_num != 0 and y_den != 0:
                rel_err = r * ((ey_num / y_num.value)**2 + (ey_den / y_den.value)**2)**0.5
                #rel_err = r * ((ey_num/y_num)**2 + (ey_den/y_den)**2)**0.5

            ratio.SetPointError(i, 0, rel_err)
        else:
            ratio.SetPoint(i, x_num, 0)
            ratio.SetPointError(i, 0, 0)

    return ratio

ROOT.gROOT.SetBatch(True)

# ---------------------------
# Arguments
# ---------------------------
if len(sys.argv) < 6:
    print("Usage: python overlay_graphs.py gen.root reco.root WRmassLabel")
    sys.exit(1)

gen_file_name  = sys.argv[1]
reco_file_name = sys.argv[2]
wr_mass_label  = sys.argv[3]
nlsp = [int(x) for x in sys.argv[4].split(",")]
legend_label1 = sys.argv[5]
legend_label2 = sys.argv[6]
scalefactor = float(sys.argv[7])
# ---------------------------
# Open Files
# ---------------------------
f_gen  = ROOT.TFile.Open(gen_file_name)
f_reco = ROOT.TFile.Open(reco_file_name)

if not f_gen or not f_reco:
    print("Error opening files")
    sys.exit(1)

# ---------------------------
# Graph base names
# ---------------------------
graph_types = [
    # "gr_significance",
    # "gr_bkgFitfail",
    # "gr_bkgYield",
    # "gr_bkgModelError",
    # "gr_bkgError",
    "gr_sigEff"
]

gen_indices = [0, 1, 2]   # from gen file

# X ranges
x_ranges = [
    (0, 100),
    (100, 200),
    (200, 300),
    (300, 400),
    (0,400)
]

# ---------------------------
# Output directory
# ---------------------------
outdir = f"OverlayPlots_{wr_mass_label}"
os.makedirs(outdir, exist_ok=True)
y_titles = {
    # "gr_significance": "Significance",
    # "gr_bkgFitfail": "Background Fit Flag",
    # "gr_bkgYield": "Background Yield",
    # "gr_bkgModelError": "Background Model Error",
    # "gr_bkgError": "Total Background Error",
    "gr_sigEff": "Signal Efficiency"
}
y_ranges = {
    "gr_sigEff": (0.0, 1.5)
    # "gr_significance": (0.0, 0.25),
    # "gr_bkgFitfail": (-0.1, 1.1),
    # "gr_bkgYield": (0.0, 500.0),
    # "gr_bkgModelError": (0.0, 200.0),
    # "gr_bkgError": (0.0, 200.0)
}
# ---------------------------
# Loop over graphs
# ---------------------------

for gtype in graph_types:
    for gen_idx in gen_indices:

        reco_idx = gen_idx   # shift by +1
        gen_idx = gen_idx+1
        gen_name  = f"{gtype}_{gen_idx}"
        reco_name = f"{gtype}_{reco_idx}"

        gr_gen  = f_gen.Get(gen_name)
        gr_reco = f_reco.Get(reco_name)

        if not gr_gen:
            print(f"Skipping {gen_name} (not found in gen)")
            continue

        if not gr_reco:
            print(f"Skipping reco {reco_name} (not found)")
            continue
        #scale_graph(gr_gen, scalefactor)
        
        nlsp_mass = nlsp[gen_idx]
        title = f"N {nlsp_mass} GeV)"
        # ---------------------------
        # Style
        # ---------------------------
        gr_gen.SetLineColor(ROOT.kBlue)
        gr_gen.SetMarkerColor(ROOT.kBlue)
        gr_gen.SetMarkerStyle(20)

        gr_reco.SetLineColor(ROOT.kRed)
        gr_reco.SetMarkerColor(ROOT.kRed)
        gr_reco.SetMarkerStyle(21)

        # ---------------------------
        # Loop over x ranges
        # ---------------------------
        for xmin, xmax in x_ranges:
            c = ROOT.TCanvas("c", "c", 800, 800)

            # Define pads
            pad1 = ROOT.TPad("pad1", "pad1", 0, 0.30, 1, 1.0)
            pad2 = ROOT.TPad("pad2", "pad2", 0, 0.0, 1, 0.30)
            
            pad1.SetBottomMargin(0.02)
            pad2.SetTopMargin(0.05)
            pad2.SetBottomMargin(0.30)
            
            pad1.Draw()
            pad2.Draw()
            
            # -------------------------
            # Upper Pad (Main Plot)
            # -------------------------
            pad1.cd()
            
            if gtype in y_ranges:
                ymin, ymax = y_ranges[gtype]
                gr_gen.SetMinimum(ymin)
                gr_gen.SetMaximum(ymax)
                
            gr_gen.Draw("ALP")
            gr_gen.GetXaxis().SetRangeUser(xmin, xmax)
            gr_gen.SetTitle(f"WR {wr_mass_label}, N {nlsp_mass} GeV")
            gr_gen.GetYaxis().SetTitle(y_titles[gtype])
            gr_gen.GetXaxis().SetLabelSize(0)
                
            gr_reco.Draw("LP SAME")
            
            leg = ROOT.TLegend(0.65, 0.75, 0.88, 0.88)
            leg.AddEntry(gr_gen, legend_label1,  "lp")
            leg.AddEntry(gr_reco,legend_label2, "lp")
            leg.Draw()

            # -------------------------
            # Lower Pad (Ratio)
            # -------------------------
            pad2.cd()
            
            ratio = make_ratio_graph(gr_reco, gr_gen)
            
            ratio.SetLineColor(ROOT.kBlack)
            ratio.SetMarkerStyle(20)
            
            ratio.Draw("AP")
            ratio.GetXaxis().SetRangeUser(xmin, xmax)
            
            ratio.GetYaxis().SetTitle("Reco / Gen")
            ratio.GetXaxis().SetTitle("Bin Index")
            
            ratio.GetYaxis().SetTitleSize(0.08)
            ratio.GetYaxis().SetTitleOffset(0.5)
            ratio.GetYaxis().SetLabelSize(0.08)
            
            ratio.GetXaxis().SetTitleSize(0.10)
            ratio.GetXaxis().SetLabelSize(0.08)
            
            ratio.SetMinimum(0.8)
            ratio.SetMaximum(1.2)
            
            # Draw unity line
            line = ROOT.TLine(xmin, 1.0, xmax, 1.0)
            line.SetLineStyle(2)
            line.Draw()
            
            # -------------------------
            # Save
            # -------------------------
            base_name = f"{outdir}/{gtype}_Gen{gen_idx}_Reco{reco_idx}_WR{wr_mass_label}_{xmin}_{xmax}"
            c.SaveAs(base_name + ".pdf")
            c.SaveAs(base_name + ".png")
            
            c.Close()
            # c = ROOT.TCanvas("c", "c", 800, 700)
            # if gtype in y_ranges:
            #     ymin, ymax = y_ranges[gtype]
            #     gr_gen.SetMinimum(ymin)
            #     gr_gen.SetMaximum(ymax)
                
            # gr_gen.Draw("ALP")
            # gr_gen.GetXaxis().SetRangeUser(xmin, xmax)
            # gr_gen.SetTitle(f"WR {wr_mass_label}, {title}")
            # gr_gen.GetXaxis().SetTitle("Bin Index")
            # gr_gen.GetYaxis().SetTitle(y_titles[gtype])

            # gr_reco.Draw("LP SAME")
                
            # # Auto y-range adjustment
            # # ymin = min(gr_gen.GetMinimum(), gr_reco.GetMinimum())
            # # ymax = max(gr_gen.GetMaximum(), gr_reco.GetMaximum())
            # #gr_gen.GetYaxis().SetRangeUser(ymin * 0.9, ymax * 1.1)

            # # Legend
            # leg = ROOT.TLegend(0.65, 0.75, 0.88, 0.88)
            # leg.AddEntry(gr_gen,  "Gen",  "lp")
            # leg.AddEntry(gr_reco, "Reco", "lp")
            # leg.Draw()

            # # Save
            # base_name = f"{outdir}/{gtype}_Gen{gen_idx}_Reco{reco_idx}_WR{wr_mass_label}_{xmin}_{xmax}"
            # c.SaveAs(base_name + ".pdf")
            # c.SaveAs(base_name + ".png")

            # c.Close()

print("All plots saved successfully.")

# import ROOT
# import sys
# import os

# ROOT.gROOT.SetBatch(True)

# # ---------------------------
# # Arguments
# # ---------------------------
# if len(sys.argv) < 4:
#     print("Usage: python overlay_graphs.py gen.root reco.root WRmassLabel")
#     sys.exit(1)

# gen_file_name  = sys.argv[1]
# reco_file_name = sys.argv[2]
# wr_mass_label  = sys.argv[3]

# # ---------------------------
# # Open Files
# # ---------------------------
# f_gen  = ROOT.TFile.Open(gen_file_name)
# f_reco = ROOT.TFile.Open(reco_file_name)

# if not f_gen or not f_reco:
#     print("Error opening files")
#     sys.exit(1)

# # ---------------------------
# # Graph base names
# # ---------------------------
# graph_types = [
#     "gr_significance",
#     "gr_bkgFitfail",
#     "gr_bkgYield",
#     "gr_bkgModelError",
#     "gr_bkgError",
#     "gr_sigEff"
# ]

# mass_indices = [0, 1, 2]

# # X ranges
# x_ranges = [
#     (0, 100),
#     (100, 200),
#     (200, 300),
#     (300, 400)
# ]

# # ---------------------------
# # Output directory
# # ---------------------------
# outdir = f"OverlayPlots_{wr_mass_label}"
# os.makedirs(outdir, exist_ok=True)

# # ---------------------------
# # Loop over graphs
# # ---------------------------
# for gtype in graph_types:
#     for idx in mass_indices:

#         name = f"{gtype}_{idx}"

#         gr_gen  = f_gen.Get(name)
#         gr_reco = f_reco.Get(name)

#         if not gr_gen or not gr_reco:
#             print(f"Skipping {name} (not found)")
#             continue

#         # Style
#         gr_gen.SetLineColor(ROOT.kBlue)
#         gr_gen.SetMarkerColor(ROOT.kBlue)
#         gr_gen.SetMarkerStyle(20)

#         gr_reco.SetLineColor(ROOT.kRed)
#         gr_reco.SetMarkerColor(ROOT.kRed)
#         gr_reco.SetMarkerStyle(21)

#         # Loop over x ranges
#         for xmin, xmax in x_ranges:

#             c = ROOT.TCanvas("c", "c", 800, 700)

#             gr_gen.Draw("AP")
#             gr_gen.GetXaxis().SetRangeUser(xmin, xmax)
#             gr_gen.SetTitle(f"{name} | WR {wr_mass_label}")
#             gr_gen.GetXaxis().SetTitle("X variable")
#             gr_gen.GetYaxis().SetTitle(name)

#             gr_reco.Draw("P SAME")

#             # Legend
#             leg = ROOT.TLegend(0.65, 0.75, 0.88, 0.88)
#             leg.AddEntry(gr_gen,  "Gen",  "lp")
#             leg.AddEntry(gr_reco, "Reco", "lp")
#             leg.Draw()

#             # Save
#             base_name = f"{outdir}/{name}_WR{wr_mass_label}_{xmin}_{xmax}"
#             c.SaveAs(base_name + ".pdf")
#             c.SaveAs(base_name + ".png")

#             c.Close()

# print("All plots saved successfully.")
