import pandas as pd
import plotly.express as px
import sys
import numpy as np

# CSV input
csv_file = sys.argv[1]
df = pd.read_csv(csv_file)

# AK4 jet pT column
ak4_pt_col = sys.argv[2] if len(sys.argv) > 2 else "Minv"

# Category
category = sys.argv[3] if len(sys.argv) > 3 else "boosted"

# Convert numeric columns
for col in ["N", "total_bkg", "Totalbkg_err", "Significance"]:
    df[col] = pd.to_numeric(df[col], errors="coerce")

# Selected N values
selected_N = [100, 500, 900, 1700]
df = df[df["N"].isin(selected_N)]

# Background uncertainty
df["BkgErrFraction"] = df["Totalbkg_err"] / df["total_bkg"]

# Normalization helper
def normalize(series):
    min_val = series.min()
    max_val = series.max()
    if max_val - min_val < 1e-8:
        return series * 0.0
    return (series - min_val) / (max_val - min_val)

# Loop over each N
for mn in sorted(df["N"].unique()):
    df_mn = df[df["N"] == mn].copy()

    # ------------------------------
    # Top 20% significance filter
    # ------------------------------
    print(f"M_N={mn}: before = {len(df[df['N']==mn])}, after = {len(df_mn)}")

    sig_cut = df_mn["Significance"].quantile(0.65)
    df_mn = df_mn[df_mn["Significance"] >= sig_cut]
    print(f"M_N={mn}: after = {len(df[df['N']==mn])}, after = {len(df_mn)}")
    #print(df_mn["BkgErrFraction"].describe())

    # ------------------------------
    # Cap uncertainty at 50% + normalize
    # ------------------------------
    #df_mn["BkgErrFractionCapped"] = df_mn["BkgErrFraction"].clip(0.0, 0.5)
    df_mn["BkgErrFractionNorm"] = df_mn["BkgErrFraction"]

    # ------------------------------
    # Parallel coordinates
    # ------------------------------
    fig = px.parallel_coordinates(
        df_mn,
        dimensions=[
            "LeadPt",
            "SubleadPt",
            "Minv",
            "total_bkg",
            "BkgErrFractionNorm",
            # "Flag",
        ],
        color="Significance",
        color_continuous_scale=px.colors.sequential.Viridis,
        range_color=(df_mn["Significance"].min(),
                     df_mn["Significance"].max()),
        labels={
            "LeadPt": "Leading pT [GeV]",
            "SubleadPt": "Subleading pT [GeV]",
            "Minv": ak4_pt_col,
            "total_bkg": "Background yield",
            "BkgErrFractionNorm": "Background uncertainty",
            # "Flag": "Fit passed",
            "Significance": "Significance",
        },
    )

    # ------------------------------
    # Axis range control
    # ------------------------------
    fig.update_traces(
        dimensions=[
            dict(range=[df_mn["LeadPt"].min(), df_mn["LeadPt"].max()]),
            dict(range=[df_mn["SubleadPt"].min(), df_mn["SubleadPt"].max()]),
            dict(range=[df_mn["Minv"].min(), df_mn["Minv"].max()]),
            dict(range=[df_mn["total_bkg"].min(), df_mn["total_bkg"].max()]),
            dict(range=[0, 0.15]),        # normalized uncertainty
            # dict(range=[-1, 1]),       # FitPassed
        ]
    )

    # Layout
    fig.update_layout(
    title=dict(
        text=f"W mass 2 TeV, M_N = {mn}, {category} (top 35% significance)",
        y=0.05,          # move title up (default ~0.95)
        yanchor="top"
    ),
    font=dict(size=20)
)

    fig.update_traces(line=dict(reversescale=True))

    fig.write_html(f"parallel_coordinates_{category}_MN_{mn}_top30.html")
    fig.show()
