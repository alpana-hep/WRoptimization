import pandas as pd
import seaborn as sns
import matplotlib.pyplot as plt
import os

file1 = 'Run2_mumu_boosted_leppt20_subleppt20_ak8jet175.txt'
file2 = 'Run2_mumu_resolved_leppt20_subleppt20_ak4jet20.txt'

def create_plots(filename, prefix):
    if not os.path.exists(filename):
        print(f"File {filename} not found.")
        return

    # Read and clean the data
    df = pd.read_csv(filename, delim_whitespace=True, comment='#')
    for col in ['mWR', 'mN', 'Mean', 'Sigma']:
        df[col] = pd.to_numeric(df[col], errors='coerce')
    df = df.dropna(subset=['mWR', 'mN', 'Mean', 'Sigma'])
    
    # Filter out mWR >= 5000
    df = df[df['mWR'] < 5000]
    
    if df.empty:
        print(f"No data left after filtering for {prefix}.")
        return

    # Pivot the data to create a 2D grid matrix suitable for a formal heatmap.
    # We use pivot_table with aggfunc='mean' to safely handle any duplicate (mWR, mN) pairs.
    pivot_mean = df.pivot_table(index='mN', columns='mWR', values='Mean', aggfunc='mean')
    
    # Sort index descending so higher 'mN' values appear at the top of the plot
    pivot_mean = pivot_mean.sort_index(ascending=False) 
    
    # --- Plot 1: Mean Heatmap ---
    plt.figure(figsize=(20, 14)) # Made figure larger to ensure text doesn't overlap
    sns.heatmap(pivot_mean, annot=True, fmt=".0f", cmap='viridis', 
                cbar_kws={'label': 'Mean'}, annot_kws={"size": 8})
    plt.title(f'{prefix} - Heatmap of Mean (mWR < 5000)', fontsize=16)
    plt.xlabel('mWR', fontsize=14)
    plt.ylabel('mN (N mass)', fontsize=14)
    plt.savefig(f'{prefix}_Mean_heatmap_annotated.png', bbox_inches='tight')
    plt.close()
    
    # --- Plot 2: Sigma Heatmap ---
    pivot_sigma = df.pivot_table(index='mN', columns='mWR', values='Sigma', aggfunc='mean')
    pivot_sigma = pivot_sigma.sort_index(ascending=False)
    
    plt.figure(figsize=(20, 14))
    sns.heatmap(pivot_sigma, annot=True, fmt=".0f", cmap='plasma', 
                cbar_kws={'label': 'Sigma'}, annot_kws={"size": 8})
    plt.title(f'{prefix} - Heatmap of Sigma (mWR < 5000)', fontsize=16)
    plt.xlabel('mWR', fontsize=14)
    plt.ylabel('mN (N mass)', fontsize=14)
    plt.savefig(f'{prefix}_Sigma_heatmap_annotated.png', bbox_inches='tight')
    plt.close()
    
    print(f"Generated annotated grid plots for {prefix}.")

create_plots(file1, 'Boosted')
create_plots(file2, 'Resolved')
