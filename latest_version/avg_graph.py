import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import sys
# ======================
# USER OPTIONS
# ======================
csv_file = sys.argv[1] #"optimization_scan_varyEff_resolved_2sigma_woFailFit.csv"
skip_N_100 = True
N_toSkip = sys.argv[2] 
save_plots = True
ak4_pt_col = sys.argv[3] if len(sys.argv) > 2 else "Minv"
category = sys.argv[4] if len(sys.argv) > 3 else "boosted"
pngname = sys.argv[5]
# ======================
# LOAD DATA
# ======================
df = pd.read_csv(csv_file)
print(df.columns)

if skip_N_100:
    df = df[df["N"] != N_toSkip]

# ==========================================================
# STAGE 1: Average and Min significance over N
# for each (LeadPt, SubleadPt, Minv)
# ==========================================================
stage1 = df.groupby(
    ["LeadPt", "SubleadPt", "Minv"]
).agg(
    avg_sig_N=("Significance", "mean"),
    min_sig_N=("Significance", "min"),
    avg_err_N=("Error", "mean"),
    min_err_N=("Error", "min")
).reset_index()

plt.rcParams.update({
    "figure.figsize": (10,5),   # wide rectangle
})

# ==========================================================
# Create index for (LeadPt, SubleadPt, Minv)
# ==========================================================
stage1["combo"] = (
    stage1["LeadPt"].astype(str) + "_" +
    stage1["SubleadPt"].astype(str) + "_" +
    stage1["Minv"].astype(str)
)

unique_combo = stage1["combo"].unique()
combo_to_index = {c: i+1 for i, c in enumerate(unique_combo)}
stage1["index"] = stage1["combo"].map(combo_to_index)


# ==========================================================
# PLOT 1: Avg Significance over N
# ==========================================================
plt.figure()
plt.errorbar(
    stage1["index"],
    stage1["avg_sig_N"],
    yerr=stage1["avg_err_N"],
    fmt='o',
    linestyle='-',
    linewidth=1.5,
    markersize=6,
    capsize=3
)
plt.xlabel(f"{ak4_pt_col} Combination Index")
plt.ylabel("Average Significance (avg over N)")
plt.title(f"{category}: Avg Significance over N")
plt.grid(True)
if save_plots:
    plt.savefig(f"Sigavg_over_N_{pngname}_{category}.png")
    plt.savefig(f"Sigavg_over_N_{pngname}_{category}.pdf")
#plt.show()


# ==========================================================
# PLOT 2: Min Significance over N
# ==========================================================
plt.figure()
plt.errorbar(
    stage1["index"],
    stage1["min_sig_N"],
    yerr=stage1["min_err_N"],
    fmt='o',
    linestyle='-',
    linewidth=1.5,
    markersize=6,
    capsize=3

)
plt.xlabel(f"{ak4_pt_col} Combination Index")
plt.ylabel("Minimum Significance (min over N)")
plt.title(f"{category}: Min Significance over N")
plt.grid(True)
if save_plots:
    plt.savefig(f"minSignif_over_N_{pngname}_{category}.png")
    plt.savefig(f"minSignif_over_N_{pngname}_{category}.pdf")
#plt.show()


# ==========================================================
# STAGE 2: Further average over SubleadPt
# for each (LeadPt, Minv)
# ==========================================================
stage2 = stage1.groupby(
    ["LeadPt", "Minv"]
).agg(
    final_avg_sig=("avg_sig_N", "mean"),
    final_min_sig=("min_sig_N", "mean"),
    final_avg_err=("avg_err_N", "mean"),
    final_min_err=("min_err_N", "mean")
).reset_index()


# ==========================================================
# Create new index for (LeadPt, Minv)
# ==========================================================
stage2["combo2"] = (
    stage2["LeadPt"].astype(str) + "_" +
    stage2["Minv"].astype(str)
)

unique_combo2 = stage2["combo2"].unique()
combo2_to_index = {c: i+1 for i, c in enumerate(unique_combo2)}
stage2["index"] = stage2["combo2"].map(combo2_to_index)


# ==========================================================
# PLOT 3: Final Avg Significance
# ==========================================================
plt.figure()
plt.errorbar(
    stage2["index"],
    stage2["final_avg_sig"],
    yerr=stage2["final_avg_err"],
    fmt='o',
    linestyle='-',
    linewidth=1.5,
    markersize=6,
    capsize=3

)
plt.xlabel("Cut Combination Index (LeadPt, Minv)")
plt.ylabel("Average Significance")
plt.title(f"{category}: Avg over N and SubleadPt")
plt.grid(True)
if save_plots:
    plt.savefig(f"Signifavg_over_N_sublead_{pngname}_{category}.png")
    plt.savefig(f"Signifavg_over_N_sublead_{pngname}_{category}.pdf")
#plt.show()


# ==========================================================
# PLOT 4: Final Min Significance
# ==========================================================
plt.figure()
plt.errorbar(
    stage2["index"],
    stage2["final_min_sig"],
    yerr=stage2["final_min_err"],
    fmt='o',
    linestyle='-',
    linewidth=1.5,
    markersize=6,
    capsize=3

)
plt.xlabel("Cut Combination Index (LeadPt, Minv)")
plt.ylabel("Minimum Significance")
plt.title(f"{category}: Min over N, Avg over SubleadPt")
plt.grid(True)
if save_plots:
    plt.savefig(f"minSignif_over_N_sublead_{pngname}_{category}.png")
    plt.savefig(f"minSignif_over_N_sublead_{pngname}_{category}.pdf")
#plt.show()
