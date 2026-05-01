#!/usr/bin/env python3
import argparse
import uproot
import numpy as np
import scipy.optimize as opt
import matplotlib.pyplot as plt
import os
import re
from hist import rebin
def rebin_histogram(hist, factor=2):
    """
    Rebin an uproot TH1D histogram by an integer factor.

    Parameters
    ----------
    hist : uproot Model_TH1D_v3
        The histogram object from uproot.
    factor : int
        Number of original bins to merge into one.

    Returns
    -------
    bin_centers : np.ndarray
        Rebinned bin centers.
    rebinned_values : np.ndarray
        Rebinned bin contents (sum of merged bins).
    rebinned_errors : np.ndarray
        Rebinned statistical errors (sqrt of summed variances).
    rebinned_edges : np.ndarray
        Rebinned bin edges.
    """

    # Original histogram data
    values = hist.values()
    variances = hist.variances() if hist.variances() is not None else values
    edges = hist.axis().edges()

    # Only full groups of bins
    nbins = len(values) // factor

    # Rebin values and errors
    rebinned_values = np.add.reduceat(values, np.arange(0, nbins*factor, factor))
    rebinned_variances = np.add.reduceat(variances, np.arange(0, nbins*factor, factor))
    rebinned_errors = np.sqrt(rebinned_variances)

    # Rebin edges
    rebinned_edges = edges[::factor]
    if edges[-1] != rebinned_edges[-1]:
        rebinned_edges = np.append(rebinned_edges, edges[-1])

    # Bin centers
    bin_centers = 0.5 * (rebinned_edges[:-1] + rebinned_edges[1:])

    return bin_centers, rebinned_values, rebinned_errors, rebinned_edges

# ---------------------- Gaussian Definition ----------------------
def gauss(x, A, mean, sigma):
    return A * np.exp(-(x - mean)**2 / (2 * sigma**2))

# ---------------------- Iterative Gaussian Fit ----------------------
# def fit_gaussian_iterative(x, y, n_iter=5, first_range=100):
#     """
#     Iterative Gaussian fit:
#     - First iteration: fit within mean ± first_range
#     - Next iterations: fit within mean ± 2*sigma
#     - Sigma and amplitude constrained to positive values
#     """
#     if len(x) == 0 or len(y) == 0:
#         return None, x, y

#     # Initial guess from peak
#     peak_idx = np.argmax(y)
#     peak_x = x[peak_idx]
#     peak_y = y[peak_idx]

#     sigma_guess = np.std(x) if np.std(x) > 0 else 50
#     params = [peak_y, peak_x, sigma_guess]

#     x_fit = x
#     y_fit = y

#     # Bounds: A>0, sigma>0, mean unrestricted
#     lower_bounds = [0, -np.inf, 1e-3]
#     upper_bounds = [np.inf, np.inf, np.inf]

#     for i in range(n_iter):
#         # Select range for fitting
#         if i == 0:
#             mask = (x > peak_x - first_range) & (x < peak_x + first_range)
#         else:
#             _, mean, sigma = params
#             mask = (x > mean - 2*sigma) & (x < mean + 2*sigma)

#         x_fit = x[mask]
#         y_fit = y[mask]

#         if len(x_fit) < 5:
#             break

#         try:
#             popt, _ = curve_fit(
#                 gauss, x_fit, y_fit, p0=params, bounds=(lower_bounds, upper_bounds), maxfev=5000
#             )
#         except Exception:
#             return None, x_fit, y_fit

#         params = popt  # Update for next iteration

#     return params, x_fit, y_fit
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
        # 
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
def save_plot(bin_centers, scaled_values, scaled_errors, fit_params, mWR, mN, histname, outdir,
              fit_x=None, fixed_window=None):
    
    plt.figure(figsize=(8,6))
    #plt.plot(bin_centers, scaled_values, 'k.', label="Histogram (scaled)")
    plt.errorbar(
        bin_centers,
        scaled_values,
        yerr=scaled_errors,
        fmt='k.',
        markersize=5,
        capsize=2,
        label="Histogram (scaled)"
    )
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
    print(f"Saved PNG: {png_path}")
    png_name = f"{hist_clean}_WR{int(mWR)}_N{int(mN)}.pdf"
    png_path = os.path.join(outdir, png_name)
    plt.savefig(png_path, dpi=150)
    print(f"Saved PDF: {png_path}")
    plt.close()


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
            bin_centers, values, errors, edges = rebin_histogram(hist, factor=4)
            # values = hist_rebinned.values()
            # edges = hist_rebinned.axes[0].edges()
            # bin_centers = 0.5 * (edges[:-1] + edges[1:])

            scaled_values = values #* 59 * 1000
            integral_scaled = np.sum(scaled_values)
            scaled_errors = errors#* 59*1000
            # ---------------------- CHOOSE FIT STRATEGY ----------------------
            # if mN < 0.20 * mWR:
            fit, xfit_vals, yfit_vals, window = fit_gaussian_fixed_window(
                bin_centers, scaled_values, mWR)
            fixed_win = window
            # else:
            #     fit, xfit_vals, yfit_vals = fit_gaussian_iterative(
            #         bin_centers, scaled_values)
            #     fixed_win = None
            if fit is None:
                safe_values = np.maximum(scaled_values, 0)
                total_counts = np.sum(safe_values)
                
                if total_counts > 0:
                    mean = float(np.average(bin_centers, weights=safe_values))
                    variance = np.average((bin_centers - mean)**2, weights=safe_values)
                    
                    # abs() acts as a final safety net against floating point precision errors
                    sigma = float(np.sqrt(abs(variance)))
                else:
                    mean = float("nan")
                    sigma = float("nan")
                # # Use scaled_values as your weights/counts
                # total_counts = np.sum(scaled_values)
                
                # # Prevent ZeroDivisionError for completely empty histograms
                # if total_counts > 0:
                #     mean = float(np.average(bin_centers, weights=scaled_values))
                #     variance = np.average((bin_centers - mean)**2, weights=scaled_values)
                #     sigma = float(np.sqrt(variance))
                # else:
                #     mean = float("nan")
                #     sigma = float("nan") 
            # if fit is None:
            #     mean = float(np.average(bin_centers, weights=counts))
            #     variance = np.average((bin_centers - mean)**2, weights=counts)
            #     sigma = float(np.sqrt(variance))
            #     # mean = float(np.argmax(scaled_values))
            #     # sigma = float("nan")
            else:
                _, mean, sigma = fit

            outfile.write(
                f"{int(mWR):5d}   {int(mN):5d}   {integral_scaled:12.2f}   {mean:8.3f}   {sigma:8.3f}\n"
            )

            # ---------------------- SAVE PNG ----------------------
            save_plot(bin_centers, scaled_values,scaled_errors, fit, mWR, mN,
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
