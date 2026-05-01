import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import sys
# ======================
# USER OPTIONS
# ======================
csv_file = sys.argv[1] #"optimization_scan_varyEff_resolved_2sigma_woFailFit.csv"
skip_N_100 = True
N_toSkip = sys.argv[2] #True
save_plots = True

# AK4 jet pT column
ak4_pt_col = sys.argv[3] if len(sys.argv) > 2 else "Minv"
# Category                                                                                                                                                                  
category = sys.argv[4] if len(sys.argv) > 3 else "boosted"
pngname = sys.argv[5] 
# ======================
# CMS STYLE SETTINGS
# ======================
plt.rcParams.update({
    "font.size": 14,
    "axes.labelsize": 16,
    "axes.titlesize": 16,
    "legend.fontsize": 13,
    "xtick.labelsize": 13,
    "ytick.labelsize": 13,
    "figure.figsize": (8,6),
    "axes.linewidth": 1.2,
})

def add_cms_label(ax, lumi=""):
    ax.text(0.02, 0.96, "CMS", transform=ax.transAxes,
            fontsize=16, fontweight='bold', verticalalignment='top')
    ax.text(0.06, 0.96, "Preliminary", transform=ax.transAxes,
            fontsize=13, style='italic', verticalalignment='top')
    if lumi:
        ax.text(0.98, 0.96, lumi, transform=ax.transAxes,
                fontsize=13, horizontalalignment='right', verticalalignment='top')


# ======================
# LOAD DATA
# ======================
df = pd.read_csv(csv_file)

if skip_N_100:
    df = df[df["N"] != N_toSkip]

# ==========================================================
# STAGE 1: Avg and Min over N
# ==========================================================
stage1 = df.groupby(
    ["LeadPt", "SubleadPt", "Minv"]
).agg(
    avg_sig_N=("Significance", "mean"),
    min_sig_N=("Significance", "min"),
    avg_err_N=("Error", lambda x: np.sqrt(np.sum(x**2)) / len(x)),
    min_err_N=("Error", "min")
).reset_index()

# ==========================================================
# STAGE 2: Further average over SubleadPt
# ==========================================================
stage2 = stage1.groupby(
    ["LeadPt", "Minv"]
).agg(
    final_avg_sig=("avg_sig_N", "mean"),
    final_min_sig=("min_sig_N", "mean"),
    final_avg_err=("avg_err_N", lambda x: np.sqrt(np.sum(x**2)) / len(x)),
    final_min_err=("min_err_N", "mean")
).reset_index()

# Sort for nice plotting
stage2 = stage2.sort_values(["LeadPt", "Minv"])


# ==========================================================
# UNIQUE LeadPt values
# ==========================================================
lead_pts = sorted(stage2["LeadPt"].unique())
markers = ['o', 's', '^', 'D', 'v', '*', 'P']


# ==========================================================
# PLOT 1: Average Significance
# ==========================================================
fig, ax = plt.subplots()

for i, lead in enumerate(lead_pts):
    subset = stage2[stage2["LeadPt"] == lead]

    ax.errorbar(
        subset["Minv"],
        subset["final_avg_sig"],
        yerr=subset["final_avg_err"],
        marker=markers[i % len(markers)],
        linestyle='-',
        label=f"Lead pT = {lead} GeV"
    )

ax.set_xlabel(f"{ak4_pt_col} Cut [GeV]")
ax.set_ylabel("Average Significance")
ax.set_title(f"{category}: Significance Scan (Avg over N,SubleadPt)")
ax.grid(True)

#add_cms_label(ax, lumi="14 TeV")

ax.legend(title="Leading Lepton pT")
plt.tight_layout()

# if save_plots:
#     plt.savefig("CMS_avg_significance.png", dpi=300)
if save_plots:
    fig.savefig(f"avg_significance_{pngname}_{category}.png", dpi=300, bbox_inches="tight")
    fig.savefig(f"avg_significance_{pngname}_{category}.pdf", bbox_inches="tight")

#plt.show()


# ==========================================================
# PLOT 2: Minimum Significance
# ==========================================================
fig, ax = plt.subplots()

for i, lead in enumerate(lead_pts):
    subset = stage2[stage2["LeadPt"] == lead]

    ax.errorbar(
        subset["Minv"],
        subset["final_min_sig"],
        yerr=subset["final_min_err"],
        marker=markers[i % len(markers)],
        linestyle='-',
        label=f"Lead pT = {lead} GeV"
    )

ax.set_xlabel(f"{ak4_pt_col} Cut [GeV]")
ax.set_ylabel("Minimum Significance")
ax.set_title(f"{category}:Significance Scan (Min over N, Avg over SubleadPt)")
ax.grid(True)

#add_cms_label(ax, lumi="14 TeV")

ax.legend(title="Leading Lepton pT")
plt.tight_layout()

if save_plots:
    fig.savefig(f"min_significance_{pngname}_{category}.png", dpi=300, bbox_inches="tight")
    fig.savefig(f"min_significance_{pngname}_{category}.pdf", bbox_inches="tight")


#plt.show()
