import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
import plotly.express as px
import argparse
import os

def normalize(series):
    """Normalize a pandas Series to a 0-1 range."""
    min_val = series.min()
    max_val = series.max()
    if max_val - min_val < 1e-8:
        return series * 0.0
    return (series - min_val) / (max_val - min_val)

def parse_args():
    parser = argparse.ArgumentParser(description="Generate multidimensional optimization plots for WR analysis.")
    parser.add_argument("-i", "--input", required=True, help="Path to the input CSV file")
    parser.add_argument("-w", "--wr_mass", default="All", help="WR Mass (used in filenames and titles)")
    parser.add_argument("-t", "--tag", default="optimization", help="Scan tag for naming output files")
    parser.add_argument("-c", "--category", default="boosted", help="Category (e.g., boosted, resolved)")
    parser.add_argument("-o", "--outdir", default=".", help="Output directory for plots")
    parser.add_argument("--skip_N", type=int, default=None, help="N mass to skip (optional)")
    
    # -----------------------------------------------------------
    # Generalized Metric Settings
    # -----------------------------------------------------------
    parser.add_argument("--metric", default="Significance", help="Metric to optimize in the dataframe")
    
    parser.add_argument("--agg", choices=['max', 'min', 'mean'], default='max', 
                        help="Aggregation method for Heatmaps and Lineplots over marginalized dimensions.")
    
    parser.add_argument("--filter_order", choices=['highest', 'lowest'], default='highest', 
                        help="For Parallel Coords: keep the 'highest' values (e.g. Significance) or 'lowest' (e.g. Background).")
    
    # Filtering (Applied ONLY to Parallel Coordinates, done PER N MASS)
    parser.add_argument("--top_n", type=int, default=None, 
                        help="Keep absolute top N points PER N MASS for Parallel Coordinates.")
    parser.add_argument("--top_frac", type=float, default=None, 
                        help="Keep top fraction of points PER N MASS for Parallel Coordinates (e.g., 0.4).")
    
    # Custom Labels and Titles
    parser.add_argument("--title", default="Optimization Scan", help="Base title for the plots")
    parser.add_argument("--xlabel", default="Minv", help="Label for the X-axis (AK4 pt col)")
    parser.add_argument("--ylabel", default="LeadPt", help="Label for the Y-axis") # CHANGED: default updated to LeadPt since Sublead is ignored
    parser.add_argument("--zlabel", default=None, help="Label for the Z-axis (Colorbar). Defaults to Agg + Metric.")
    
    return parser.parse_args()

def main():
    args = parse_args()
    
    # ======================
    # SETUP & LOAD DATA
    # ======================
    if not os.path.exists(args.outdir):
        os.makedirs(args.outdir)

    print(f"Loading data from: {args.input}")
    df = pd.read_csv(args.input)
    
    # Calculate Background Error Fraction
    if "Totalbkg_err" in df.columns and "total_bkg" in df.columns:
        df["BkgErrFraction"] = df["Totalbkg_err"] / df["total_bkg"]

    # --- NEW: Intercept Totalbkg_err and use Fraction instead ---
    if args.metric == "Totalbkg_err":
        print("\n[NOTE]: You requested 'Totalbkg_err'. Automatically converting metric to optimize 'BkgErrFraction' instead.\n")
        args.metric = "BkgErrFraction"

    if args.metric not in df.columns:
        raise ValueError(f"Metric '{args.metric}' not found in the CSV columns: {df.columns.tolist()}")

    # Convert necessary columns to numeric (handling potential errors)
    numeric_cols = ["N", "total_bkg", "Totalbkg_err", args.metric]
    for col in numeric_cols:
        if col in df.columns:
            df[col] = pd.to_numeric(df[col], errors="coerce")

    if args.skip_N is not None:
        print(f"Skipping N mass = {args.skip_N}")
        df = df[df["N"] != args.skip_N]

    # --- Explicit W Mass in filename ---
    file_base = f"{args.tag}_Wmass_{args.wr_mass}_{args.category}_{args.metric}_{args.agg}_noSublead"

    plt.rcParams.update({'figure.figsize': (10, 6)})
    sns.set_theme(style="whitegrid")

    # Set dynamic wording based on aggregation choice
    if args.agg == 'max':
        agg_word = "Maximum"
    elif args.agg == 'min':
        agg_word = "Minimum"
    else:
        agg_word = "Average"
        
    zlabel = args.zlabel if args.zlabel else f"{agg_word} {args.metric}"

    # ==========================================================
    # PLOT 1: Heatmap (Y vs X)
    # ==========================================================
    print(f"Generating Heatmap using {args.agg}() aggregation...")
    
    # CHANGED: Group by LeadPt and Minv, implicitly aggregating over SubleadPt (and N)
    heatmap_data = df.groupby(["LeadPt", "SubleadPt"])[args.metric].agg(args.agg).reset_index()
    pivot_df = heatmap_data.pivot(index="LeadPt", columns="SubleadPt", values=args.metric)

    plt.figure()
    sns.heatmap(pivot_df, annot=True, cmap="viridis", fmt=".2f", cbar_kws={'label': zlabel})
    plt.title(f"{args.title}\nHeatmap ({agg_word} over N and SubleadPt)")
    plt.xlabel(args.xlabel)
    plt.ylabel(args.ylabel)
    plt.gca().invert_yaxis() 
    plt.tight_layout()
    plt.savefig(os.path.join(args.outdir, f"Heatmap_{file_base}.png"))
    plt.savefig(os.path.join(args.outdir, f"Heatmap_{file_base}.pdf"))
    plt.close()

    # ==========================================================
    # PLOT 2: Overlaid Line Plots
    # ==========================================================
    print("Generating Line Plots...")
    plt.figure()
    # CHANGED: Map x to Minv and hue to LeadPt
    sns.lineplot(data=heatmap_data, x="SubleadPt", y=args.metric, hue="LeadPt", marker="o", palette="tab10")
    plt.title(f"{args.title}\n{agg_word} {args.metric} vs {args.xlabel} for different {args.ylabel}")
    plt.xlabel(args.xlabel)
    plt.ylabel(zlabel) 
    plt.grid(True)
    plt.legend(title=args.ylabel)
    plt.tight_layout()
    plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.png"))
    plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.pdf"))
    plt.close()

    # ==========================================================
    # PLOT 3: Facet Grid by N mass
    # ==========================================================
    print("Generating Facet Grid...")
    if "N" in df.columns:
        # CHANGED: Facet data grouped by N, LeadPt and Minv
        facet_data = df.groupby(["N", "LeadPt", "SubleadPt"])[args.metric].agg(args.agg).reset_index()
        
        g = sns.FacetGrid(facet_data, col="N", col_wrap=3, height=4, aspect=1.2)
        g.map_dataframe(sns.lineplot, x="SubleadPt", y=args.metric, hue="LeadPt", marker="o", palette="Set1")
        g.add_legend(title=args.ylabel)
        g.set_axis_labels(args.xlabel, zlabel)
        g.fig.subplots_adjust(top=0.88)
        g.fig.suptitle(f"{args.title}\n{agg_word} {args.metric} Across different N masses")
        
        plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.png"))
        plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.pdf"))
        plt.close()

    # ==========================================================
    # PLOT 4: Parallel Coordinates
    # ==========================================================
    print("Generating Parallel Coordinates Plot...")
    
    df_pc = df.copy()
    
    if "N" in df_pc.columns:
        # 1. Normalize Background Uncertainty PER N MASS
        if "BkgErrFraction" in df_pc.columns:
            df_pc["BkgErrFractionNorm"] = df_pc.groupby("N")["BkgErrFraction"].transform(normalize)

        # 2. Filter Top N or Top Frac PER N MASS dynamically based on filter_order
        if args.top_n is not None or args.top_frac is not None:
            ascending_sort = (args.filter_order == 'lowest')
            
            df_pc['rank'] = df_pc.groupby('N')[args.metric].rank(ascending=ascending_sort, method='first')
            
            if args.top_n is not None:
                df_pc = df_pc[df_pc['rank'] <= args.top_n]
                print(f"  -> Filtered PC Plot: Kept {args.filter_order} {args.top_n} points per N mass. (Total rows: {len(df_pc)})")
            
            elif args.top_frac is not None:
                df_pc['count'] = df_pc.groupby('N')[args.metric].transform('count')
                df_pc = df_pc[df_pc['rank'] <= np.maximum(1, np.floor(df_pc['count'] * args.top_frac))]
                df_pc = df_pc.drop(columns=['count'])
                print(f"  -> Filtered PC Plot: Kept {args.filter_order} {args.top_frac*100:.0f}% of points per N mass. (Total rows: {len(df_pc)})")
                
            df_pc = df_pc.drop(columns=['rank']).reset_index(drop=True)

        # 3. Define requested columns and labels
        # CHANGED: Removed SubleadPt from pc_cols
        pc_cols = ["N", "LeadPt", "SubleadPt", "total_bkg"]
        if args.metric != "BkgErrFraction":
            pc_cols.insert(3, "BkgErrFractionNorm")

        available_pc_cols = [col for col in pc_cols if col in df_pc.columns]

        labels_dict = {
            "N": "N Mass",
            "LeadPt": "Lead Pt",
            "SubleadPt": "SubleadPt",  
            "BkgErrFractionNorm": "Bkg Unc. (Norm)",
            "total_bkg": "Bkg Yield",
            args.metric: args.metric
        }

        # 4. Generate the single combined plot
        fig = px.parallel_coordinates(
            df_pc,
            dimensions=available_pc_cols,
            color=args.metric,
            color_continuous_scale=px.colors.diverging.Tealrose,
            labels=labels_dict
        )

        fig.update_layout(font=dict(size=14))
        fig.update_layout(
            title=f"W mass {args.wr_mass} GeV, {args.category.capitalize()} - {args.metric} Optimization",
            font=dict(size=16)
        )

        html_path = os.path.join(args.outdir, f"ParallelCoords_{file_base}_All_N.html")
        fig.write_html(html_path)
        print(f"Saved: {html_path}")
    else:
        print("Column 'N' not found. Skipping Parallel Coordinates plot.")

    print("\nAll plots generated successfully!")

if __name__ == "__main__":
    main()
    


# import pandas as pd
# import numpy as np
# import matplotlib.pyplot as plt
# import seaborn as sns
# import plotly.express as px
# import argparse
# import os

# def normalize(series):
#     """Normalize a pandas Series to a 0-1 range."""
#     min_val = series.min()
#     max_val = series.max()
#     if max_val - min_val < 1e-8:
#         return series * 0.0
#     return (series - min_val) / (max_val - min_val)

# def parse_args():
#     parser = argparse.ArgumentParser(description="Generate multidimensional optimization plots for WR analysis.")
#     parser.add_argument("-i", "--input", required=True, help="Path to the input CSV file")
#     parser.add_argument("-w", "--wr_mass", default="All", help="WR Mass (used in filenames and titles)")
#     parser.add_argument("-t", "--tag", default="optimization", help="Scan tag for naming output files")
#     parser.add_argument("-c", "--category", default="boosted", help="Category (e.g., boosted, resolved)")
#     parser.add_argument("-o", "--outdir", default=".", help="Output directory for plots")
#     parser.add_argument("--skip_N", type=int, default=None, help="N mass to skip (optional)")
    
#     # -----------------------------------------------------------
#     # Generalized Metric Settings
#     # -----------------------------------------------------------
#     parser.add_argument("--metric", default="Significance", help="Metric to optimize in the dataframe")
    
#     parser.add_argument("--agg", choices=['max', 'min', 'mean'], default='max', 
#                         help="Aggregation method for Heatmaps and Lineplots over marginalized dimensions.")
    
#     parser.add_argument("--filter_order", choices=['highest', 'lowest'], default='highest', 
#                         help="For Parallel Coords: keep the 'highest' values (e.g. Significance) or 'lowest' (e.g. Background).")
    
#     # Filtering (Applied ONLY to Parallel Coordinates, done PER N MASS)
#     parser.add_argument("--top_n", type=int, default=None, 
#                         help="Keep absolute top N points PER N MASS for Parallel Coordinates.")
#     parser.add_argument("--top_frac", type=float, default=None, 
#                         help="Keep top fraction of points PER N MASS for Parallel Coordinates (e.g., 0.4).")
    
#     # Custom Labels and Titles
#     parser.add_argument("--title", default="Optimization Scan", help="Base title for the plots")
#     parser.add_argument("--xlabel", default="Minv", help="Label for the X-axis (AK4 pt col)")
#     parser.add_argument("--ylabel", default="LeadPt", help="Label for the Y-axis")
#     parser.add_argument("--zlabel", default=None, help="Label for the Z-axis (Colorbar). Defaults to Agg + Metric.")
    
#     return parser.parse_args()

# def main():
#     args = parse_args()
    
#     # ======================
#     # SETUP & LOAD DATA
#     # ======================
#     if not os.path.exists(args.outdir):
#         os.makedirs(args.outdir)

#     print(f"Loading data from: {args.input}")
#     df = pd.read_csv(args.input)
    
#     # Calculate Background Error Fraction
#     if "Totalbkg_err" in df.columns and "total_bkg" in df.columns:
#         df["BkgErrFraction"] = df["Totalbkg_err"] / df["total_bkg"]

#     # --- NEW: Intercept Totalbkg_err and use Fraction instead ---
#     if args.metric == "Totalbkg_err":
#         print("\n[NOTE]: You requested 'Totalbkg_err'. Automatically converting metric to optimize 'BkgErrFraction' instead.\n")
#         args.metric = "BkgErrFraction"

#     if args.metric not in df.columns:
#         raise ValueError(f"Metric '{args.metric}' not found in the CSV columns: {df.columns.tolist()}")

#     # Convert necessary columns to numeric (handling potential errors)
#     numeric_cols = ["N", "total_bkg", "Totalbkg_err", args.metric]
#     for col in numeric_cols:
#         if col in df.columns:
#             df[col] = pd.to_numeric(df[col], errors="coerce")

#     if args.skip_N is not None:
#         print(f"Skipping N mass = {args.skip_N}")
#         df = df[df["N"] != args.skip_N]

#     # --- NEW: Explicit W Mass in filename ---
#     file_base = f"{args.tag}_Wmass_{args.wr_mass}_{args.category}_{args.metric}_{args.agg}"

#     plt.rcParams.update({'figure.figsize': (10, 6)})
#     sns.set_theme(style="whitegrid")

#     # Set dynamic wording based on aggregation choice
#     if args.agg == 'max':
#         agg_word = "Maximum"
#     elif args.agg == 'min':
#         agg_word = "Minimum"
#     else:
#         agg_word = "Average"
        
#     zlabel = args.zlabel if args.zlabel else f"{agg_word} {args.metric}"

#     # ==========================================================
#     # PLOT 1: Heatmap (Y vs X)
#     # ==========================================================
#     print(f"Generating Heatmap using {args.agg}() aggregation...")
    
#     heatmap_data = df.groupby(["Minv", "SubleadPt"])[args.metric].agg(args.agg).reset_index()
#     pivot_df = heatmap_data.pivot(index="Minv", columns="SubleadPt", values=args.metric)

#     plt.figure()
#     sns.heatmap(pivot_df, annot=True, cmap="viridis", fmt=".2f", cbar_kws={'label': zlabel})
#     plt.title(f"{args.title}\nHeatmap ({agg_word} over N and SubleadPt)")
#     plt.xlabel(args.xlabel)
#     plt.ylabel(args.ylabel)
#     plt.gca().invert_yaxis() 
#     plt.tight_layout()
#     plt.savefig(os.path.join(args.outdir, f"Heatmap_{file_base}.png"))
#     plt.savefig(os.path.join(args.outdir, f"Heatmap_{file_base}.pdf"))
#     plt.close()

#     # ==========================================================
#     # PLOT 2: Overlaid Line Plots
#     # ==========================================================
#     print("Generating Line Plots...")
#     plt.figure()
#     sns.lineplot(data=heatmap_data, x="SubleadPt", y=args.metric, hue="Minv", marker="o", palette="tab10")
#     plt.title(f"{args.title}\n{agg_word} {args.metric} vs {args.xlabel} for different {args.ylabel}")
#     plt.xlabel(args.xlabel)
#     plt.ylabel(zlabel) 
#     plt.grid(True)
#     plt.legend(title=args.ylabel)
#     plt.tight_layout()
#     plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.png"))
#     plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.pdf"))
#     plt.close()

#     # ==========================================================
#     # PLOT 3: Facet Grid by N mass
#     # ==========================================================
#     print("Generating Facet Grid...")
#     if "N" in df.columns:
#         facet_data = df.groupby(["N", "Minv", "SubleadPt"])[args.metric].agg(args.agg).reset_index()
        
#         g = sns.FacetGrid(facet_data, col="N", col_wrap=3, height=4, aspect=1.2)
#         g.map_dataframe(sns.lineplot, x="SubleadPt", y=args.metric, hue="Minv", marker="o", palette="Set1")
#         g.add_legend(title=args.ylabel)
#         g.set_axis_labels(args.xlabel, zlabel)
#         g.fig.subplots_adjust(top=0.88)
#         g.fig.suptitle(f"{args.title}\n{agg_word} {args.metric} Across different N masses")
        
#         plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.png"))
#         plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.pdf"))
#         plt.close()

#     # ==========================================================
#     # PLOT 4: Parallel Coordinates
#     # ==========================================================
#     print("Generating Parallel Coordinates Plot...")
    
#     df_pc = df.copy()
    
#     if "N" in df_pc.columns:
#         # 1. Normalize Background Uncertainty PER N MASS
#         if "BkgErrFraction" in df_pc.columns:
#             df_pc["BkgErrFractionNorm"] = df_pc.groupby("N")["BkgErrFraction"].transform(normalize)

#         # 2. Filter Top N or Top Frac PER N MASS dynamically based on filter_order
#         if args.top_n is not None or args.top_frac is not None:
#             ascending_sort = (args.filter_order == 'lowest')
            
#             df_pc['rank'] = df_pc.groupby('N')[args.metric].rank(ascending=ascending_sort, method='first')
            
#             if args.top_n is not None:
#                 df_pc = df_pc[df_pc['rank'] <= args.top_n]
#                 print(f"  -> Filtered PC Plot: Kept {args.filter_order} {args.top_n} points per N mass. (Total rows: {len(df_pc)})")
            
#             elif args.top_frac is not None:
#                 df_pc['count'] = df_pc.groupby('N')[args.metric].transform('count')
#                 df_pc = df_pc[df_pc['rank'] <= np.maximum(1, np.floor(df_pc['count'] * args.top_frac))]
#                 df_pc = df_pc.drop(columns=['count'])
#                 print(f"  -> Filtered PC Plot: Kept {args.filter_order} {args.top_frac*100:.0f}% of points per N mass. (Total rows: {len(df_pc)})")
                
#             df_pc = df_pc.drop(columns=['rank']).reset_index(drop=True)

#         # 3. Define requested columns and labels
#         # If the target metric is already BkgErrFraction, we don't need BkgErrFractionNorm to appear twice
#         pc_cols = ["N", "LeadPt", "SubleadPt", "Minv", "total_bkg"]
#         if args.metric != "BkgErrFraction":
#             pc_cols.insert(4, "BkgErrFractionNorm")

#         available_pc_cols = [col for col in pc_cols if col in df_pc.columns]

#         labels_dict = {
#             "N": "N Mass",
#             "LeadPt": args.zlabel, #"Lead Pt",
#             "SubleadPt": args.ylabel,#"Sublead Pt",
#             "Minv": args.xlabel,  
#             "BkgErrFractionNorm": "Bkg Unc. (Norm)",
#             "total_bkg": "Bkg Yield",
#             args.metric: args.metric
#         }

#         # 4. Generate the single combined plot
#         fig = px.parallel_coordinates(
#             df_pc,
#             dimensions=available_pc_cols,
#             color=args.metric,
#             color_continuous_scale=px.colors.diverging.Tealrose,
#             labels=labels_dict
#         )

#         fig.update_layout(font=dict(size=14))
#         fig.update_layout(
#             title=f"W mass {args.wr_mass} GeV, {args.category.capitalize()} - {args.metric} Optimization",
#             font=dict(size=16)
#         )

#         html_path = os.path.join(args.outdir, f"ParallelCoords_{file_base}_All_N.html")
#         fig.write_html(html_path)
#         print(f"Saved: {html_path}")
#     else:
#         print("Column 'N' not found. Skipping Parallel Coordinates plot.")

#     print("\nAll plots generated successfully!")

# if __name__ == "__main__":
#     main()
