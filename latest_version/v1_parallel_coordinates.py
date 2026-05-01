import pandas as pd
import plotly.express as px
import sys

# CSV input
csv_file = sys.argv[1] #"optimization_scan_varyEff_boosted_2sigma.csv"
df = pd.read_csv(csv_file)

# AK4 jet pT column (first argument)
ak4_pt_col = sys.argv[2] if len(sys.argv) > 2 else "Minv"

# Category: resolved / boosted (second argument)
category = sys.argv[3] if len(sys.argv) > 3 else "boosted"

# Convert necessary columns
df["N"] = pd.to_numeric(df["N"], errors="coerce")
df["total_bkg"] = pd.to_numeric(df["total_bkg"], errors="coerce")
df["Totalbkg_err"] = pd.to_numeric(df["Totalbkg_err"], errors="coerce")
df["Significance"] = pd.to_numeric(df["Significance"], errors="coerce")

# Selected N values
selected_N = [100, 500, 900, 1700]
df = df[df["N"].isin(selected_N)]

# 4th dimension: background uncertainty fraction
df["BkgErrFraction"] = df["Totalbkg_err"] / df["total_bkg"]

# Columns to plot: LeadPt, SubleadPt, AK4 jet pT, BkgErrFraction
plot_cols = ["LeadPt", "SubleadPt", "Minv", "BkgErrFraction"]

# Normalize function
def normalize(series):
    min_val = series.min()
    max_val = series.max()
    if max_val - min_val < 1e-8:
        return series * 0.0
    return (series - min_val) / (max_val - min_val)

# Loop over each N
for mn in sorted(df["N"].unique()):
    df_mn = df[df["N"] == mn].copy()
    print(mn)
    # Normalize background uncertainty
    df_mn["BkgErrFractionNorm"] = normalize(df_mn["BkgErrFraction"])
    #df_mn[plot_cols] = normalize(df_mn[plot_cols] )
    # Create parallel coordinates plot
    # fig = px.parallel_coordinates(
    # df_mn,
    # dimensions=["LeadPt", "SubleadPt", ak4_pt_col, "BkgErrFractionNorm"],
    # color="Significance",  # your normalized F.O.M column
    # color_continuous_scale=px.colors.sequential.Inferno,  # light â dark
    # range_color=(df_mn["FOM"].min(), df_mn["FOM"].max()),
    # labels={
    #     "LeadPt": "Lead Pt",
    #     "SubleadPt": "Sublead Pt",
    #     ak4_pt_col: ak4_pt_label,
    #     "BkgErrFractionNorm": "Background Uncertainty",
    #     "FOM": "F.O.M"
    # }
    # )

    fig = px.parallel_coordinates(
        df_mn,
        dimensions=["LeadPt", "SubleadPt", "Minv", "BkgErrFractionNorm","total_bkg","Flag"],
        color="Significance",  # F.O.M
        #color_continuous_scale=px.colors.sequential.Inferno,  # bright to dark
        range_color=(df_mn["Significance"].min(), df_mn["Significance"].max()),
        color_continuous_scale=px.colors.sequential.Viridis,
        labels={
            "LeadPt": "Lead Pt",
            "SubleadPt": "Sublead Pt",
            "Minv": ak4_pt_col,
            "BkgErrFractionNorm": "Background Uncertainty",
            "total_bkg" : "Background Yield",
            "Flag" : "FitPassed",
            "Significance": "F.O.M"
        },
    )

    # Update layout: title and font
    fig.update_layout(font=dict(size=18))  # increase axis label size
    fig.update_layout(
        title=f"W mass 2 TeV, M_N = {mn}, {category}",
        font=dict(size=16)
    )

    # Save and show
    fig.write_html(f"parallel_coordinates_{category}_MN_{mn}.html")
    fig.show()

# import pandas as pd
# import plotly.express as px

# # Load CSV
# df = pd.read_csv("optimization_scan_varyEff_boosted_2sigma.csv")

# # Filter for specific N values
# selected_N = [100, 500, 900, 1700]
# df = df[df["N"].isin(selected_N)]
# print("Unique N values after filter:", df["N"].unique())

# # Compute fourth dimension: Totalbkg_err / total_bkg (0-1 scale as percentage)
# df["Totalbkg_ratio"] = df["Totalbkg_err"] / df["total_bkg"]

# # Columns to plot
# plot_cols = ["LeadPt", "SubleadPt", "Minv", "Totalbkg_ratio"]

# # Safe normalization function
# def safe_normalize(series):
#     min_val = series.min()
#     max_val = series.max()
#     if max_val - min_val < 1e-8:
#         return series * 0.0
#     return (series - min_val) / (max_val - min_val)

# # Normalize columns except Significance
# df[plot_cols] = df[plot_cols].apply(safe_normalize)

# # Loop over filtered N values
# for mn in sorted(df["N"].unique()):
#     df_mn = df[df["N"] == mn].copy()
    
#     # Normalize Significance **per N**
#     df_mn["Significance_norm"] = safe_normalize(df_mn["Significance"])
    
#     fig = px.parallel_coordinates(
#         df_mn,
#         dimensions=plot_cols,
#         color="Significance_norm",
#         color_continuous_scale=px.colors.sequential.Viridis,
#         range_color=(0, 1)  # normalized per N
#     )

#     fig.update_layout(
#         title=f"Parallel Coordinates M_N = {int(mn)} GeV"
#     )

#     fig.write_html(f"parallel_coordinates_MN_{int(mn)}.html")
#     fig.show()


# import pandas as pd
# import plotly.express as px

# # Load CSV
# df = pd.read_csv("optimization_scan_varyEff_boosted_2sigma.csv")

# print("Columns:", df.columns.tolist())  # Should print a clean list including 'N'
# print(df.dtypes)
# df["N"] = df["N"].astype(str).str.replace("'", "").astype(int)
# # Filter for specific N values, e.g., 100, 500, 900, 1700
# selected_N = [100, 500, 900, 1700]
# df = df[df["N"].isin(selected_N)]
# print(df["N"].unique())
# print(df["N"].apply(lambda x: f"'{x}'").unique())  # show quotes

# print("Unique N values after filter:", df["N"].unique())

# # Columns to plot
# plot_cols = ["LeadPt", "SubleadPt", "Minv"]

# def safe_normalize(series):
#     min_val = series.min()
#     max_val = series.max()
#     if max_val - min_val < 1e-8:
#         return series * 0.0
#     return (series - min_val) / (max_val - min_val)

# # Loop over filtered N values
# for mn in sorted(df["N"].unique()):
#     df_mn = df[df["N"] == mn].copy()
#     df_mn[plot_cols] = df_mn[plot_cols].apply(safe_normalize)

#     fig = px.parallel_coordinates(
#         df_mn,
#         dimensions=plot_cols,
#         color="Significance",
#         color_continuous_scale=px.colors.sequential.Viridis,
#         range_color=(df["Significance"].min(), df["Significance"].max()),
#     )
#     fig.update_layout(title=f"Parallel Coordinates M_N = {int(mn)} GeV")
#     fig.write_html(f"parallel_coordinates_MN_{int(mn)}.html")
#     fig.show()

# for mn in sorted(df["N"].dropna().unique()):

#     df_mn = df[df["N"] == mn].copy()

#     if df_mn.empty:
#         print(f"No entries for M_N = {mn}")
#         continue

#     # Normalize *within this M_N slice*
#     df_mn[plot_cols] = df_mn[plot_cols].apply(safe_normalize)

#     fig = px.parallel_coordinates(
#         df_mn,
#         dimensions=plot_cols,
#         color="Significance",
#         color_continuous_scale=px.colors.sequential.Viridis,
#         title=f"Parallel Coordinates — M_N = {mn} GeV"
#     )

#     fig.show()
