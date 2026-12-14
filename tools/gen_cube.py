#!/usr/bin/env python3
"""Map the owner's 10x10x10 cube onto what FTL Substrate v0 actually runs.

Owner badge (OK/ADAPT/EXCL/OVER) is copied from the CSV. Substrate support is
independent: native, adapter, or roadmap. A cell is the worst of its three axes.
"""
import csv
import sys
from collections import Counter

PREC = {
    "Y0": "native",   # binary +/-1 packed dot
    "Y1": "native",   # ternary b1.58
    "Y2": "native",   # int4 group block
    "Y3": "adapter",  # NF4 LUT dequant
    "Y4": "adapter",  # E2M1/MX-style codec only
    "Y5": "native",   # int8
    "Y6": "adapter",  # FP8 E4M3 storage codec
    "Y7": "adapter",  # FP16/BF16 storage codec, arithmetic in wider host floats
    "Y8": "native",   # Q16.16 is a real op; FP32 host values are the same cell's other half
    "Y9": "native",   # mixed formats + Philox stochastic rounding
}
MODEL = {
    "X0": "native",   # LIF step
    "X1": "adapter",  # scalar CfC caricature, not the full closed form
    "X2": "roadmap",  # sLTC as published
    "X3": "adapter",  # diagonal scan primitive, not a full Mamba/S4
    "X4": "adapter",  # small modern Hopfield settle
    "X5": "roadmap",  # KAN
    "X6": "adapter",  # dCaAP XOR caricature
    "X7": "roadmap",  # active inference / predictive coding
    "X8": "native",   # VSA bind/bundle/permute
    "X9": "adapter",  # Chemoton counters + CA, not a full NCA
}
GEOM = {
    "Z0": "native",
    "Z1": "adapter",  # delay field exists on the packed block
    "Z2": "adapter",  # Watts-Strogatz rewire
    "Z3": "roadmap",
    "Z4": "roadmap",
    "Z5": "native",   # toroidal grid (Life)
    "Z6": "adapter",  # SE(2) quarter-turns; SE(3) is not implemented
    "Z7": "adapter",  # k-WTA
    "Z8": "roadmap",
    "Z9": "roadmap",
}
RANK = {"roadmap": 0, "adapter": 1, "native": 2}
NAME = {0: "roadmap", 1: "adapter", 2: "native"}


def cell_support(x, y, z):
    return NAME[min(RANK[MODEL[x]], RANK[PREC[y]], RANK[GEOM[z]])]


def main():
    src, dst = sys.argv[1], sys.argv[2]
    with open(src, newline="", encoding="utf-8-sig") as f:
        rows = list(csv.DictReader(f))
    counts = Counter()
    owner = Counter()
    lines = []
    for r in rows:
        sup = cell_support(r["X_Code"], r["Y_Code"], r["Z_Code"])
        counts[sup] += 1
        owner[r["Compatibility_Badge"]] += 1
        lines.append(
            f"| {r['Cell_ID']} | {r['X_Model']} | {r['Y_Precision']} | {r['Z_Geometry']} | {r['Compatibility_Badge']} | {sup} |"
        )
    parts = []
    parts.append("# Cube coverage\n")
    parts.append(
        "Generated from `spec/alife_cube_v3.csv` by `tools/gen_cube.py`. "
        "The owner badge is the v3 compatibility label (OK / ADAPT / EXCL / OVER). "
        "Substrate support is what this repository actually executes.\n"
    )
    parts.append("A cell is **native** only when the model primitive, the numeric format, and the geometry all have a native implementation. Otherwise it is **adapter** or **roadmap**, matching the weakest axis.\n")
    parts.append("## Axis support\n")
    parts.append("| axis | id | support | note |")
    parts.append("| --- | --- | --- | --- |")
    notes_m = {
        "X0": "fsa_lif_step",
        "X1": "fsa_cfc_step scalar",
        "X2": "not the Vanhalle & Gielen model",
        "X3": "fsa_scan_step diagonal recurrence",
        "X4": "fsa_hopfield_step, small m",
        "X5": "no spline LUT network",
        "X6": "fsa_dcaap_xor truth table",
        "X7": "no predictive-coding stack",
        "X8": "fsa_vsa_bind/bundle/permute",
        "X9": "chemoton counters + Wang/Life CA",
    }
    notes_p = {
        "Y0": "packed bipolar dot",
        "Y1": "5 trits/byte and 19-byte block",
        "Y2": "28-byte int4 block",
        "Y3": "16-level NF4 table",
        "Y4": "E2M1 codec, not a full MX kernel",
        "Y5": "int8 dot, int64 accumulator",
        "Y6": "E4M3 codec",
        "Y7": "fp16 and bf16 codecs",
        "Y8": "Q16.16 add/mul; FP32 is host IEEE",
        "Y9": "per-layer format tag + Philox rounding",
    }
    notes_z = {
        "Z0": "dense vectors",
        "Z1": "uint16 delay on the block",
        "Z2": "fsa_watts_strogatz",
        "Z3": "no hub-sphere router",
        "Z4": "no hyperbolic embedding",
        "Z5": "toroidal Life grid",
        "Z6": "SE(2) quarter-turn pose",
        "Z7": "fsa_kwta",
        "Z8": "no sleep prune",
        "Z9": "no nested modules",
    }
    for code, name in [
        ("X0", "LIF/AdEx"), ("X1", "CfC"), ("X2", "sLTC"), ("X3", "Mamba/S4"),
        ("X4", "Hopfield"), ("X5", "KAN"), ("X6", "dCaAP"), ("X7", "Active Inf"),
        ("X8", "VSA"), ("X9", "NCA/Chemoton"),
    ]:
        parts.append(f"| model | {code} {name} | {MODEL[code]} | {notes_m[code]} |")
    for code in [f"Y{i}" for i in range(10)]:
        parts.append(f"| precision | {code} | {PREC[code]} | {notes_p[code]} |")
    for code in [f"Z{i}" for i in range(10)]:
        parts.append(f"| geometry | {code} | {GEOM[code]} | {notes_z[code]} |")
    parts.append("\n## Counts\n")
    parts.append(f"- cells: {len(rows)}")
    parts.append(f"- substrate native: {counts['native']}")
    parts.append(f"- substrate adapter: {counts['adapter']}")
    parts.append(f"- substrate roadmap: {counts['roadmap']}")
    parts.append("- owner badges: " + ", ".join(f"{k} {v}" for k, v in sorted(owner.items())))
    parts.append("\nEXCL and OVER are the owner's labels. We do not promote an excluded cell to native.\n")
    parts.append("## Cells\n")
    parts.append("| cell | model | precision | geometry | owner | substrate |")
    parts.append("| --- | --- | --- | --- | --- | --- |")
    parts.extend(lines)
    parts.append("")
    text = "\n".join(parts)
    with open(dst, "w", encoding="utf-8") as f:
        f.write(text)
    print(f"wrote {dst} native={counts['native']} adapter={counts['adapter']} roadmap={counts['roadmap']}")


if __name__ == "__main__":
    main()
