import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
import seaborn as sns
import plotly.express as px
import argparse
import os

def parse_args():
    parser = argparse.ArgumentParser(description="Generate multidimensional optimization plots for WR analysis.")
    parser.add_argument("-i", "--input", required=True, help="Path to the input CSV file")
    parser.add_argument("-w", "--wr_mass", default="All", help="WR Mass (used in filenames)")
    parser.add_argument("-t", "--tag", default="optimization", help="Scan tag for naming output files")
    parser.add_argument("-o", "--outdir", default=".", help="Output directory for plots")
    parser.add_argument("--skip_N", type=int, default=None, help="N mass to skip (optional)")
    
    # Aggregation Method
    parser.add_argument("--agg", choices=['max', 'mean'], default='max', 
                        help="Choose to plot the 'max' or 'mean' (average) significance.")
    
    # Custom Labels and Titles
    parser.add_argument("--metric", default="Significance", help="Metric to optimize in the dataframe")
    parser.add_argument("--title", default="Optimization Scan", help="Base title for the plots")
    parser.add_argument("--xlabel", default="Minv", help="Label for the X-axis")
    parser.add_argument("--ylabel", default="LeadPt", help="Label for the Y-axis")
    
    # We will dynamically set zlabel if the user doesn't provide one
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
    
    if args.metric not in df.columns:
        raise ValueError(f"Metric '{args.metric}' not found in the CSV columns: {df.columns.tolist()}")

    if args.skip_N is not None:
        print(f"Skipping N mass = {args.skip_N}")
        df = df[df["N"] != args.skip_N]

    file_base = f"{args.tag}_WR{args.wr_mass}_{args.agg}"

    plt.rcParams.update({'figure.figsize': (10, 6)})
    sns.set_theme(style="whitegrid")

    # Determine wording based on aggregation
    agg_word = "Maximum" if args.agg == 'max' else "Average"
    zlabel = args.zlabel if args.zlabel else f"{agg_word} {args.metric}"

    # ==========================================================
    # PLOT 1: Heatmap (Y vs X)
    # ==========================================================
    print(f"Generating Heatmap using {args.agg}() aggregation...")
    
    # Apply chosen aggregation method
    if args.agg == 'max':
        heatmap_data = df.groupby(["LeadPt", "Minv"])[args.metric].max().reset_index()
    else:
        heatmap_data = df.groupby(["LeadPt", "Minv"])[args.metric].mean().reset_index()

    pivot_df = heatmap_data.pivot(index="LeadPt", columns="Minv", values=args.metric)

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
    sns.lineplot(data=heatmap_data, x="Minv", y=args.metric, hue="LeadPt", marker="o", palette="tab10")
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
        if args.agg == 'max':
            facet_data = df.groupby(["N", "LeadPt", "Minv"])[args.metric].max().reset_index()
        else:
            facet_data = df.groupby(["N", "LeadPt", "Minv"])[args.metric].mean().reset_index()
        
        g = sns.FacetGrid(facet_data, col="N", col_wrap=3, height=4, aspect=1.2)
        g.map_dataframe(sns.lineplot, x="Minv", y=args.metric, hue="LeadPt", marker="o", palette="Set1")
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
    
    # Note: Parallel coordinates does NOT aggregate, it shows the raw data rows.
    # Therefore it is unaffected by the --agg flag, but we update the title to clarify.
    pc_cols = ["N", "LeadPt", "SubleadPt", "Minv", args.metric]
    available_pc_cols = [col for col in pc_cols if col in df.columns]

    fig = px.parallel_coordinates(
        df, 
        color=args.metric, 
        dimensions=available_pc_cols,
        color_continuous_scale=px.colors.diverging.Tealrose,
        title=f"{args.title} - Parallel Coordinates (Raw unaggregated combinations)"
    )
    
    html_path = os.path.join(args.outdir, f"ParallelCoords_{file_base}.html")
    fig.write_html(html_path)

    print("All plots generated successfully!")

if __name__ == "__main__":
    main()
