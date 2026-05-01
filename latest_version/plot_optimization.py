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
    parser.add_argument("-w", "--wr_mass", default="All", help="WR Mass (used in titles and filenames)")
    parser.add_argument("-t", "--tag", default="optimization", help="Scan tag for naming output files")
    parser.add_argument("-c", "--category", default="boosted", help="Category (e.g., boosted, resolved)")
    parser.add_argument("-m", "--metric", default="Significance", help="Metric to optimize (default: Significance)")
    parser.add_argument("-o", "--outdir", default=".", help="Output directory for plots")
    parser.add_argument("--skip_N", type=int, default=None, help="N mass to skip (optional)")
    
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
    
    # Check if metric exists
    if args.metric not in df.columns:
        raise ValueError(f"Metric '{args.metric}' not found in the CSV columns: {df.columns.tolist()}")

    # Optional: Skip a specific N mass
    if args.skip_N is not None:
        print(f"Skipping N mass = {args.skip_N}")
        df = df[df["N"] != args.skip_N]

    # File naming base
    file_base = f"{args.tag}_WR{args.wr_mass}_{args.category}"

    # Set general plotting style
    plt.rcParams.update({'figure.figsize': (10, 6)})
    sns.set_theme(style="whitegrid")

    # ==========================================================
    # PLOT 1: Heatmap (LeadPt vs Minv)
    # Maximized over N and SubleadPt
    # ==========================================================
    print("Generating Heatmap...")
    heatmap_data = df.groupby(["LeadPt", "Minv"])[args.metric].max().reset_index()
    pivot_df = heatmap_data.pivot(index="LeadPt", columns="Minv", values=args.metric)

    plt.figure()
    sns.heatmap(pivot_df, annot=True, cmap="viridis", fmt=".2f", cbar_kws={'label': f'Max {args.metric}'})
    plt.title(f"WR {args.wr_mass} {args.category.capitalize()}: Max {args.metric} vs LeadPt and Minv\n(Maximized over N and SubleadPt)")
    plt.xlabel("Minv")
    plt.ylabel("LeadPt")
    plt.gca().invert_yaxis() # Put higher Pt at the top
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
    plt.title(f"WR {args.wr_mass} {args.category.capitalize()}: Max {args.metric} vs Minv")
    plt.xlabel("Minv")
    plt.ylabel(f"Maximum {args.metric}")
    plt.grid(True)
    plt.legend(title="Lead Pt")
    plt.tight_layout()
    plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.png"))
    plt.savefig(os.path.join(args.outdir, f"Lineplot_{file_base}.pdf"))
    plt.close()

    # ==========================================================
    # PLOT 3: Facet Grid by N mass
    # ==========================================================
    print("Generating Facet Grid...")
    if "N" in df.columns:
        # Maximize over SubleadPt for each N
        facet_data = df.groupby(["N", "LeadPt", "Minv"])[args.metric].max().reset_index()
        
        g = sns.FacetGrid(facet_data, col="N", col_wrap=3, height=4, aspect=1.2)
        g.map_dataframe(sns.lineplot, x="Minv", y=args.metric, hue="LeadPt", marker="o", palette="Set1")
        g.add_legend(title="Lead Pt")
        g.set_axis_labels("Minv", f"Max {args.metric}")
        g.fig.subplots_adjust(top=0.88)
        g.fig.suptitle(f"WR {args.wr_mass} {args.category.capitalize()}: {args.metric} vs Minv across N masses")
        
        plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.png"))
        plt.savefig(os.path.join(args.outdir, f"FacetGrid_{file_base}.pdf"))
        plt.close()
    else:
        print("Column 'N' not found. Skipping Facet Grid.")

    # ==========================================================
    # PLOT 4: Parallel Coordinates (Interactive HTML)
    # ==========================================================
    print("Generating Parallel Coordinates Plot...")
    
    # Filter to only the columns that make sense for parallel coordinates
    # You can add or remove columns here based on what's physically meaningful
    pc_cols = ["N", "LeadPt", "SubleadPt", "Minv", args.metric]
    
    # Ensure all requested columns are actually in the dataframe
    available_pc_cols = [col for col in pc_cols if col in df.columns]

    fig = px.parallel_coordinates(
        df, 
        color=args.metric, 
        dimensions=available_pc_cols,
        color_continuous_scale=px.colors.diverging.Tealrose,
        title=f"Optimization Space (WR {args.wr_mass}, {args.category.capitalize()})"
    )
    
    html_path = os.path.join(args.outdir, f"ParallelCoords_{file_base}.html")
    fig.write_html(html_path)
    print(f"Parallel coordinates saved as interactive HTML to: {html_path}")

    print("\nAll plots generated successfully!")

if __name__ == "__main__":
    main()
