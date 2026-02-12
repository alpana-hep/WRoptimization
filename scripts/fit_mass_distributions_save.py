#!/usr/bin/env python3
import argparse
import uproot
import numpy as np
import scipy.optimize as opt
import matplotlib.pyplot as plt
import os
import re

# ---------------------- Gaussian Definition ----------------------
def gauss(x, A, mean, sigma):
    return A * np.exp(-(x - mean)**2 / (2 * sigma**2))

# ---------------------- Iterative Gaussian Fit ----------------------
def fit_gaussian_iterative(x, y):
    if len(x) == 0:
        return None, x, y

    peak_idx = np.argmax(y)
    peak_x = x[peak_idx]
    peak_y = y[peak_idx]

    sigma_guess = np.std(x) if np.std(x) > 0 else 50
    params = [peak_y, peak_x, sigma_guess]

    x_fit = x
    y_fit = y

    for _ in range(5):
        try:
            popt, _ = opt.curve_fit(gauss, x_fit, y_fit, p0=params, maxfev=5000)
        except Exception:
            return None, x_fit, y_fit

        A, mean, sigma = popt

        mask = (x > mean - 2 * sigma) & (x < mean + 2 * sigma)
        x_fit = x[mask]
        y_fit = y[mask]

        if len(x_fit) < 5:
            break

        params = popt

    return params, x_fit, y_fit

# ---------------------- Fixed Window Fit ----------------------
def fit_gaussian_fixed_window(x, y, mWR):
    fit_min = mWR - 500
    fit_max = mWR + 500

    mask = (x >= fit_min) & (x <= fit_max)
    xw = x[mask]
    yw = y[mask]

    if len(xw) < 10:
        return None, xw, yw, (fit_min, fit_max)

    peak_idx = np.argmax(yw)
    params = [yw[peak_idx], xw[peak_idx], 100.0]

    try:
        popt, _ = opt.curve_fit(gauss, xw, yw, p0=params, maxfev=5000)
        return popt, xw, yw, (fit_min, fit_max)
    except Exception:
        return None, xw, yw, (fit_min, fit_max)

# ---------------------- Plotting ----------------------
def save_plot(bin_centers, scaled_values, fit_params, mWR, mN, histname, outdir,
              fit_x=None, fixed_window=None):
    
    plt.figure(figsize=(8,6))
    plt.plot(bin_centers, scaled_values, 'k.', label="Histogram (scaled)")

    if fit_params is not None:
        A, mean, sigma = fit_params
        xfit = np.linspace(min(bin_centers), max(bin_centers), 2000)
        yfit = gauss(xfit, A, mean, sigma)
        plt.plot(xfit, yfit, 'r-', lw=2, label="Gaussian Fit")
        label_text = f"Mean = {mean:.1f}\nSigma = {sigma:.1f}"
    else:
        mean = np.argmax(scaled_values)
        sigma = float("nan")
        label_text = "Fit failed"

    # Highlight fit window (for light N)
    if fixed_window is not None:
        plt.axvspan(fixed_window[0], fixed_window[1], color="yellow", alpha=0.2,
                    label="Fit Window")

    plt.title(f"WR={mWR}, N={mN}")
    plt.xlabel("Mass (GeV)")
    plt.ylabel("Scaled Counts")
    plt.legend(loc="upper right")

    # Text box
    plt.text(0.65, 0.75, label_text, transform=plt.gca().transAxes,
             fontsize=12, bbox=dict(facecolor='white', alpha=0.7))

    # Filename
    hist_clean = histname.replace("/", "_")
    png_name = f"{hist_clean}_WR{int(mWR)}_N{int(mN)}.png"
    png_path = os.path.join(outdir, png_name)

    plt.savefig(png_path, dpi=150)
    plt.close()

    print(f"Saved PNG: {png_path}")


# ---------------------- Main Processing Function ----------------------
def process_directory(directory, histname, outname):

    root_files = sorted([f for f in os.listdir(directory)
                         if f.startswith("WRAnalyzer_signal") and f.endswith(".root")])

    if not root_files:
        print("No matching ROOT files found.")
        return

    outdir = "fit_plots"
    os.makedirs(outdir, exist_ok=True)

    with open(outname, "w") as outfile:
        outfile.write("mWR   mN   Integral_scaled   Mean   Sigma\n")

        for fname in root_files:
            filepath = os.path.join(directory, fname)
            print(f"\nProcessing {filepath} ...")

            # Extract masses WRxxxx_Nyyy
            m = re.search(r"WR(\d+)_N(\d+)", fname)
            if not m:
                print("Filename mass parse failed, skipping.")
                continue
            mWR = float(m.group(1))
            mN = float(m.group(2))

            try:
                file = uproot.open(filepath)
                hist = file[histname]
            except Exception as e:
                print(f"Error accessing histogram: {e}")
                continue

            values = hist.values()
            edges = hist.axes[0].edges()
            bin_centers = 0.5 * (edges[:-1] + edges[1:])

            scaled_values = values * 59 * 1000
            integral_scaled = np.sum(scaled_values)

            # ---------------------- CHOOSE FIT STRATEGY ----------------------
            if mN < 0.20 * mWR:
                fit, xfit_vals, yfit_vals, window = fit_gaussian_fixed_window(
                    bin_centers, scaled_values, mWR)
                fixed_win = window
            else:
                fit, xfit_vals, yfit_vals = fit_gaussian_iterative(
                    bin_centers, scaled_values)
                fixed_win = None

            if fit is None:
                mean = float(np.argmax(scaled_values))
                sigma = float("nan")
            else:
                _, mean, sigma = fit

            outfile.write(
                f"{int(mWR):5d}   {int(mN):5d}   {integral_scaled:12.2f}   {mean:8.3f}   {sigma:8.3f}\n"
            )

            # ---------------------- SAVE PNG ----------------------
            save_plot(bin_centers, scaled_values, fit, mWR, mN,
                      histname, outdir, fit_x=xfit_vals,
                      fixed_window=fixed_win)

    print(f"\nFinished. Output saved to: {outname}")
    print(f"PNG plots saved in: {outdir}")


# ---------------------- CLI ----------------------
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", required=True)
    parser.add_argument("--hist", required=True)
    parser.add_argument("--out", required=True)
    args = parser.parse_args()

    process_directory(args.dir, args.hist, args.out)


if __name__ == "__main__":
    main()
