import pandas as pd
import plotly.express as px
import sys
# Load your data
df = pd.read_csv(sys.argv[1])#,encoding="utf-8", errors="ignore")#"optimization_scan_trueEff_resolved_mll.csv")

# Normalize columns for plotting
cols_to_normalize = ["LeadPt", "SubleadPt", "Minv"]
df[cols_to_normalize] = df[cols_to_normalize].apply(lambda x: (x - x.min()) / (x.max() - x.min()))

# Optional: rename columns for nicer labels
df_renamed = df.rename(columns={
    "LeadPt": "Lead Pt",
    "SubleadPt": "Sublead Pt",
    "Minv": "Invariant Mass",
    "Significance": "Significance"
})

# Create parallel coordinates plot with continuous coloring by Significance
fig = px.parallel_coordinates(
    df_renamed,
    dimensions=["Lead Pt", "Sublead Pt", "Invariant Mass"],
    color="Significance",
    color_continuous_scale=px.colors.sequential.Viridis,
    labels={
        "Lead Pt": "Leading Pt",
        "Sublead Pt": "Subleading Pt",
        "Invariant Mass": "Minv",
        "Significance": "Significance"
    }
)

fig.update_layout(
    title="Parallel Coordinates: Optimization Scan",
    plot_bgcolor='white',
    paper_bgcolor='white'
)

fig.show()

# fig.write_image("optimization_scan_parallel.png", width=1400, height=600)
# fig.write_image("optimization_scan_parallel.pdf", width=1400, height=600)
# import pandas as pd
# import matplotlib.pyplot as plt
# from pandas.plotting import parallel_coordinates
# from matplotlib import cm
# import sys
# # Load data
# df = pd.read_csv(sys.argv[1])#"optimization_scan_trueEff_resolved_mll.csv")

# # Normalize columns manually to 0-1
# cols_to_normalize = ["LeadPt", "SubleadPt", "Minv"]
# df[cols_to_normalize] = df[cols_to_normalize].apply(lambda x: (x - x.min()) / (x.max() - x.min()))

# # Bin significance for coloring (optional)
# df["sig_bin"] = pd.qcut(df["Significance"], q=6, labels=False)

# # # Map sig_bin to colors
# # colors = cm.viridis(df["sig_bin"] / df["sig_bin"].max())

# # # Choose a qualitative colormap for discrete bins
# # colormap = cm.get_cmap("tab10", 6)  # 6 discrete colors

# # colors = [colormap(i) for i in range(6)]  # one color per sig_bin
# # plt.figure(figsize=(14,6))
# # parallel_coordinates(
# #     df[["LeadPt","SubleadPt","Minv","sig_bin"]],
# #     class_column="sig_bin",
# #     color=colors,
# #     linewidth=1,
# #     alpha=0.7
# # )

# # Ensure contiguous integers starting from 0
# df["sig_bin"] = df["sig_bin"].astype(int)

# # Discrete colormap with same number of colors as bins
# # n_bins = df["sig_bin"].nunique()
# # colormap = cm.get_cmap("tab10", n_bins)
# # colors = [colormap(i-1) for i in range(n_bins)]

# # # Number of bins
# # n_bins = df["sig_bin"].nunique()

# # # Get a discrete colormap
# # colormap = cm.get_cmap("tab10", n_bins)
# # colors = [colormap(i) for i in range(n_bins)]

# parallel_coordinates(
#     df[["LeadPt","SubleadPt","Minv","sig_bin"]],
#     class_column="sig_bin",
#     colormap=cm.viridis,
#     #color=colors,  # one color per class
#     linewidth=1,
#     alpha=0.7
# )

# # plt.figure(figsize=(14,6))
# # parallel_coordinates(
# #     df[["LeadPt","SubleadPt","Minv","sig_bin"]],
# #     class_column="sig_bin",
# #     color=colors,
# #     linewidth=1,
# #     alpha=0.6
# # )

# plt.title("Parallel coordinates: optimization scan", fontsize=16)
# plt.xlabel("Variables")
# plt.ylabel("Normalized scale")
# plt.grid(True, linestyle='--', alpha=0.5)
# plt.tight_layout()
# plt.show()






























# import pandas as pd
# import matplotlib.pyplot as plt
# from pandas.plotting import parallel_coordinates
# import matplotlib.cm as cm

# import pandas as pd
# import matplotlib.pyplot as plt
# from pandas.plotting import parallel_coordinates
# from matplotlib import cm
# from sklearn.preprocessing import MinMaxScaler

# # Load data
# df = pd.read_csv("optimization_scan_trueEff_resolved_mll.csv")

# # Normalize columns for parallel coordinates
# cols_to_normalize = ["LeadPt", "SubleadPt", "Minv"]
# scaler = MinMaxScaler()
# df[cols_to_normalize] = scaler.fit_transform(df[cols_to_normalize])

# # Bin significance for coloring (optional: for discrete color bins)
# df["sig_bin"] = pd.qcut(df["Significance"], q=6, labels=False)

# # Optional: map sig_bin to colors (continuous coloring can also be done)
# colors = cm.viridis(df["sig_bin"] / df["sig_bin"].max())

# plt.figure(figsize=(14,6))
# parallel_coordinates(
#     df[["LeadPt","SubleadPt","Minv","sig_bin"]],
#     class_column="sig_bin",
#     color=colors,
#     linewidth=1,
#     alpha=0.6
# )

# plt.title("Parallel coordinates: optimization scan", fontsize=16)
# plt.xlabel("Variables")
# plt.ylabel("Normalized scale")
# plt.grid(True, linestyle='--', alpha=0.5)
# plt.tight_layout()
# plt.show()

# Load data
# df = pd.read_csv("optimization_scan_trueEff_resolved_mll.csv")

# # Bin significance for coloring
# df["sig_bin"] = pd.qcut(df["Significance"], q=6, labels=False)

# plt.figure(figsize=(12,6))
# parallel_coordinates(
#     df[["LeadPt","SubleadPt","Minv","sig_bin"]],
#     class_column="sig_bin",
#     colormap=cm.viridis,
#     linewidth=1.2,
#     alpha=0.7
# )

# plt.title("Parallel coordinates: optimization scan")
# plt.ylabel("Normalized scale")
# plt.grid(True)
# plt.tight_layout()
# plt.show()
