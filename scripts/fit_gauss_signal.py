import uproot
import numpy as np
import scipy.optimize as opt
import glob
import re
import argparse
import os

# ---------------------------
# Gaussian
# ---------------------------
def gauss(x, A, mean, sigma):
    return A * np.exp(-(x - mean)**2 / (2 * sigma**2))


# ---------------------------
# Robust iterative Gaussian fit
# ---------------------------
def fit_gaussian_iterative(bin_centers, values, iterations=3):
    mask = values > 0
    x = bin_centers[mask]
    y = values[mask]
    
    # Require minimum statistics to even attempt a Gaussian fit
    if len(x) < 10 or np.sum(values) < 5:
        return None

    # mask = values > 0
    # x = bin_centers[mask]
    # y = values[mask]

    # if len(x) < 5:
    #     return None

    try:
        mean_guess = x[np.argmax(y)]
        sigma_guess = np.std(np.repeat(x, y.astype(int))) if np.sum(y) > 0 else 50.0
        A_guess = np.max(y)

        params = [A_guess, mean_guess, sigma_guess]

        for _ in range(iterations):
            popt, _ = opt.curve_fit(gauss, x, y, p0=params, maxfev=20000)

            A, mean, sigma = popt
            params = popt

            # update fitting window
            mask = (bin_centers >= mean - 2 * sigma) & (bin_centers <= mean + 2 * sigma)
            x = bin_centers[mask]
            y = values[mask]

            if len(x) < 5:
                break

        return params

    except Exception:
        return None


# ---------------------------
# Extract WR and N masses from filename
# ---------------------------
def extract_masses(filename):
    mWR = re.search(r"WR(\d+)", filename)
    mN = re.search(r"N(\d+)", filename)
    if mWR and mN:
        return int(mWR.group(1)), int(mN.group(1))
    return None, None


# ---------------------------
# Main
# ---------------------------
def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dir", required=True)
    parser.add_argument("--hist", required=True)
    parser.add_argument("--out", required=True)
    parser.add_argument("--scale", type=float, default=59000, help="Scale factor for histogram (default=59000)")
    args = parser.parse_args()

    files = glob.glob(os.path.join(args.dir, "WRAnalyzer_signal*.root"))

    if len(files) == 0:
        print("[ERROR] No matching ROOT files found.")
        return

    print(f"[INFO] Found {len(files)} files.")
    print(f"[INFO] Histogram scale factor = {args.scale}\n")

    with open(args.out, "w") as fout:
        fout.write("mWR   mN    Integral_scaled    Mean    Sigma\n")

        for file in files:
            print(f"[INFO] Processing {file}")

            mWR, mN = extract_masses(file)
            if mWR is None:
                print("  [WARN] Could not extract masses → skipping.")
                continue

            try:
                with uproot.open(file) as f:
                    if args.hist not in f:
                        print(f"  [ERROR] Histogram '{args.hist}' missing → skipping.")
                        continue

                    hist = f[args.hist]

                    values = hist.values()
                    edges = hist.axes[0].edges()
                    bin_centers = 0.5 * (edges[:-1] + edges[1:])

                # ---- SCALE HERE ----
                values = values * args.scale

                # integral after scaling
                integral = float(np.sum(values))

                if integral == 0:
                    print("  [WARN] Histogram is empty after scaling → skipping.")
                    continue

                params = fit_gaussian_iterative(bin_centers, values)

                if params is None:
                    print("  [WARN] Fit failed → skipping.")
                    continue

                A, mean, sigma = params

                fout.write(f"{mWR:6d} {mN:6d} {integral:14.2f} {mean:10.3f} {sigma:10.3f}\n")
                fout.flush()
                os.fsync(fout.fileno())

                print(f"  [OK] mWR={mWR}, mN={mN}, mean={mean:.2f}, sigma={sigma:.2f}, integral={integral:.1f}")

            except Exception as e:
                print(f"  [ERROR] File failed: {e}")
                continue

    print(f"\n[INFO] Output saved to: {args.out}")


if __name__ == "__main__":
    main()
