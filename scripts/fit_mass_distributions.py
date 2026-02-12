#!/usr/bin/env python3
import argparse
import uproot
import numpy as np
import scipy.optimize as opt
import os
import re

# ---------------------- Gaussian Definition ----------------------
def gauss(x, A, mean, sigma):
    return A * np.exp(-(x - mean)**2 / (2 * sigma**2))


# ---------------------- Iterative Gaussian Fit ----------------------
def fit_gaussian_iterative(x, y):
    """Iteratively fit a Gaussian around the peak."""
    if len(x) == 0:
        return None

    peak_idx = np.argmax(y)
    peak_x = x[peak_idx]
    peak_y = y[peak_idx]

    # Initial guess
    sigma_guess = np.std(x) if np.std(x) > 0 else 50
    params = [peak_y, peak_x, sigma_guess]

    for _ in range(5):
        try:
            popt, _ = opt.curve_fit(gauss, x, y, p0=params, maxfev=5000)
        except Exception:
            return None

        A, mean, sigma = popt

        # Restrict fit region to ±2σ
        mask = (x > mean - 2 * sigma) & (x < mean + 2 * sigma)
        x_fit = x[mask]
        y_fit = y[mask]

        if len(x_fit) < 5:
            break

        params = popt
        x = x_fit
        y = y_fit

    return params


# ---------------------- Fixed Window Fit for Light N ----------------------
def fit_gaussian_fixed_window(x, y, mWR):
    """Fit Gaussian only within [mWR - 500, mWR + 500]."""
    fit_min = mWR - 500
    fit_max = mWR + 500

    mask = (x >= fit_min) & (x <= fit_max)
    xw = x[mask]
    yw = y[mask]

    if len(xw) < 10:
        return None

    peak_idx = np.argmax(yw)
    params = [yw[peak_idx], xw[peak_idx], 100.0]

    try:
        popt, _ = opt.curve_fit(gauss, xw, yw, p0=params, maxfev=5000)
        return popt
    except Exception:
        return None


# ---------------------- Main Loop ----------------------
def process_directory(directory, histname, outname):

    root_files = sorted([f for f in os.listdir(directory) if f.startswith("WRAnalyzer_signal") and f.endswith(".root")])

    if not root_files:
        print("No matching ROOT files found.")
        return

    with open(outname, "w") as outfile:
        outfile.write("mWR   mN   Integral_scaled   Mean   Sigma\n")

        for fname in root_files:
            filepath = os.path.join(directory, fname)
            print(f"\nProcessing {filepath} ...")

            # Extract masses from filename (WR8000_N1500)
            m = re.search(r"WR(\d+)_N(\d+)", fname)
            if not m:
                print("Could not extract masses, skipping.")
                continue
            mWR = float(m.group(1))
            mN = float(m.group(2))

            try:
                file = uproot.open(filepath)
            except Exception as e:
                print(f"Error opening {fname}: {e}")
                continue

            try:
                hist = file[histname]
            except Exception:
                print(f"Histogram {histname} NOT FOUND in {fname}")
                continue

            values = hist.values()
            edges = hist.axes[0].edges()
            bin_centers = 0.5 * (edges[:-1] + edges[1:])

            # Scale histogram
            scaled_values = values * 59 * 1000
            integral_scaled = np.sum(scaled_values)
            if mWR == 8000 :
                continue
            # ---------------- Gaussian Fit Logic ----------------
            if mN < 0.20 * mWR:
                # Light N → restricted window fit
                fit = fit_gaussian_fixed_window(bin_centers, scaled_values, mWR)
            else:
                # Default iterative Gaussian fit
                fit = fit_gaussian_iterative(bin_centers, scaled_values)

            if fit is None:
                mean = float(np.argmax(scaled_values))
                sigma = float("nan")
            else:
                A, mean, sigma = fit

            outfile.write(f"{int(mWR):5d}   {int(mN):5d}   {integral_scaled:12.2f}   {mean:8.3f}   {sigma:8.3f}\n")

    print(f"\nFinished. Output saved to: {outname}")


# ---------------------- CLI ----------------------
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", required=True, help="Directory containing ROOT files")
    parser.add_argument("--hist", required=True, help="Histogram path inside ROOT file")
    parser.add_argument("--out", required=True, help="Output text filename")

    args = parser.parse_args()
    process_directory(args.dir, args.hist, args.out)


if __name__ == "__main__":
    main()
