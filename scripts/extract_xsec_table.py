import json
import re

with open("Run3Summer22_signal_skimmed_fileset.json") as f:
    data = json.load(f)

out = []

pattern = r"WRtoNEltoElElJJ_MWR(\d+)_N(\d+)_Tune"

for key, val in data.items():
    m = re.search(pattern, key)
    if not m:
        continue

    MWR = int(m.group(1))
    MN = int(m.group(2))
    xsec = val["metadata"]["xsec"]

    out.append((MWR, MN, xsec))

# Write plain text table
with open("wr_xsec_table.txt", "w") as f:
    for MWR, MN, xsec in out:
        f.write(f"{MWR} {MN} {xsec}\n")
