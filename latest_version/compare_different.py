import pandas as pd
import matplotlib.pyplot as plt
import argparse
import os
import numpy as np

def main():
    parser = argparse.ArgumentParser(description='Compare variables from two CSV files across combinations for each N mass.')
    parser.add_argument('file1', type=str, help='Path to the first CSV file')
    parser.add_argument('file2', type=str, help='Path to the second CSV file')
    parser.add_argument('--leg1', type=str, default='File 1', help='Legend label for the first file')
    parser.add_argument('--leg2', type=str, default='File 2', help='Legend label for the second file')
    parser.add_argument('--outdir', type=str, default='plots_by_N', help='Directory to save output plots')
    
    args = parser.parse_args()

    # Create output directory
    os.makedirs(args.outdir, exist_ok=True)

    print(f"Loading {args.file1} and {args.file2}...")
    df1 = pd.read_csv(args.file1)
    df2 = pd.read_csv(args.file2)

    # Auto-detect column names based on standard conventions in your file
    cols = df1.columns
    lead_col = next((c for c in cols if 'Lead' in c and 'Sub' not in c), 'LeadPt')
    sublead_col = next((c for c in cols if 'Sublead' in c), 'SubleadPt')
    minv_col = next((c for c in cols if 'Minv' in c), 'Minv')

    variables_to_compare = ['Significance', 'bkg_modelErr', 'Totalbkg_err']

    # Find common N masses across both files
    common_n_masses = np.intersect1d(df1['N'].unique(), df2['N'].unique())
    print(f"Found {len(common_n_masses)} common N masses: {common_n_masses}")

    for n_mass in common_n_masses:
        # Filter both dataframes for the current N mass
        d1 = df1[df1['N'] == n_mass]
        d2 = df2[df2['N'] == n_mass]
        
        # Merge the two dataframes on the Lead/Sublead/Minv combinations 
        # This ensures the points are perfectly aligned for the ratio calculation
        merge_cols = [lead_col, sublead_col, minv_col]
        merged = pd.merge(d1, d2, on=merge_cols, suffixes=('_1', '_2'), how='inner')
        
        if merged.empty:
            print(f"No matching parameter combinations found for N={n_mass}. Skipping.")
            continue
            
        # Create X-axis labels representing the combinations (e.g., "30-30-175")
        x_labels = merged[lead_col].astype(str) + '-' + merged[sublead_col].astype(str) + '-' + merged[minv_col].astype(str)
        x_indices = np.arange(len(merged)) # Numeric index for plotting
        
        for var in variables_to_compare:
            var1 = f"{var}_1"
            var2 = f"{var}_2"
            
            if var1 not in merged.columns or var2 not in merged.columns:
                print(f"Warning: Variable '{var}' not found. Skipping.")
                continue
            
            # Setup Figure
            fig = plt.figure(figsize=(14, 8)) # Made slightly wider to accommodate x-labels
            gs = fig.add_gridspec(2, 1, height_ratios=[3, 1], hspace=0.1)
            
            # --- Top Panel (Main Plot) ---
            ax1 = fig.add_subplot(gs[0])
            ax1.plot(x_indices, merged[var1], marker='o', linestyle='-', color='blue', label=args.leg1)
            ax1.plot(x_indices, merged[var2], marker='s', linestyle='--', color='red', label=args.leg2)
            
            ax1.set_ylabel(var, fontsize=12)
            ax1.set_title(f'Comparison of {var} for N = {n_mass}')
            ax1.set_xticks(x_indices)
            ax1.set_xticklabels([]) # Hide x-labels on top panel
            ax1.grid(True, linestyle=':', alpha=0.7)
            ax1.legend(loc='best')
            
            # --- Bottom Panel (Ratio Plot) ---
            ax2 = fig.add_subplot(gs[1], sharex=ax1)
            
            # Calculate Ratio (File1 / File2). Small epsilon added to prevent division by zero.
            ratio = merged[var1].values / (merged[var2].values + 1e-10)
            
            ax2.plot(x_indices, ratio, marker='^', linestyle='-', color='black')
            ax2.axhline(1.0, color='gray', linestyle='--')
            
            # Apply the combination strings as X-axis labels and rotate them
            ax2.set_xticks(x_indices)
            ax2.set_xticklabels(x_labels, rotation=90, fontsize=9)
            ax2.set_xlabel(f'Combinations ({lead_col} - {sublead_col} - {minv_col})', fontsize=12)
            ax2.set_ylabel('Ratio', fontsize=10)
            ax2.grid(True, linestyle=':', alpha=0.7)
            
            # Dynamic Y-axis limits for ratio panel
            min_ratio, max_ratio = min(ratio), max(ratio)
            if max_ratio - min_ratio < 0.1: # If flat ratio, fix axes nicely
                ax2.set_ylim(0.9, 1.1)
            else:
                ax2.set_ylim(min_ratio * 0.9, max_ratio * 1.1)
            
            # Save the plot
            filename = f"Compare_{var}_N{n_mass}.png"
            filepath = os.path.join(args.outdir, filename)
            plt.savefig(filepath, dpi=300, bbox_inches='tight')
            plt.close(fig)
            
        print(f"Generated plots for N = {n_mass}")

    print(f"All plots saved to the '{args.outdir}' directory.")

if __name__ == "__main__":
    main()
