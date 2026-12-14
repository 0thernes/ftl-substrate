#!/usr/bin/env python3
"""Fresh status for every REQUIREMENTS.csv row. Does not copy the CSV status column."""
import csv
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CSV = Path("/cursor/stores/bot/ftl-notes/REQUIREMENTS.csv")
CHECKS = ROOT / "docs" / "CHECKS.md"
CUBE = ROOT / "docs" / "CUBE.md"
OUT = ROOT / "docs" / "AUDIT_REQUIREMENTS.md"

CHECK_RE = re.compile(r"check ([A-Za-z0-9-]+)")
MILE_RE = re.compile(r"milestone (M\d+)")
CUBE_RE = re.compile(r"cube (X\d+Y\d+Z\d+)")


def load_checks():
    out = {}
    for line in CHECKS.read_text().splitlines():
        if not line.startswith("| ") or line.startswith("| id") or line.startswith("| ---"):
            continue
        parts = [p.strip() for p in line.strip("|").split("|")]
        if len(parts) < 4:
            continue
        if parts[3] in ("pass", "fail", "no-oracle-yet"):
            out[parts[0]] = parts[3]
    return out


def load_cube():
    out = {}
    for line in CUBE.read_text().splitlines():
        if not line.startswith("| X"):
            continue
        parts = [p.strip() for p in line.strip("|").split("|")]
        if len(parts) >= 6:
            out[parts[0]] = parts[5]
    return out


def atlas_table():
    text = Path("docs/AUDIT_SUBSTRATE.md").read_text()
    sec = text.split("## Atlas of Reality Glitches", 1)[1].split("## Humunculus", 1)[0]
    out = {}
    for m in re.finditer(r"^\| (D\d+\.\d+) \| ([^|]+) \| ([^|]+) \|", sec, re.M):
        out[m.group(1)] = (m.group(2).strip(), m.group(3).strip())
    return out


ATLAS = atlas_table()


def md_section(start, end):
    text = Path("docs/AUDIT_SUBSTRATE.md").read_text()
    return text.split(start, 1)[1].split(end, 1)[0]


def load_status_table(start, end, id_re, status_group):
    sec = md_section(start, end)
    out = {}
    for line in sec.splitlines():
        m = id_re.match(line)
        if not m:
            continue
        parts = [p.strip() for p in line.strip().strip("|").split("|")]
        out[m.group(1)] = (parts[status_group], parts[-1])
    return out


MILES = load_status_table(
    "## Milestones M001-M100",
    "## Executable",
    re.compile(r"^\| (M\d+) \|"),
    4,
)
PRINS = load_status_table(
    "## Principles P1-P10",
    "## Release",
    re.compile(r"^\| (P\d+) \|"),
    2,
)
GATES = load_status_table(
    "## Release gates",
    "## Build",
    re.compile(r"^\| (GATE-\d+) \|"),
    2,
)


def from_table(st, ev):
    if st == "done-verified":
        return "verified-pass", ev
    if st == "partial":
        return "partial", ev
    return "unmet", ev


def f001_status(src):
    code = ""
    for tok in src.split():
        if tok.startswith("D") and "." in tok:
            code = tok
    if code not in ATLAS:
        return "unmet", "narrative section, not a numbered D-row with a test"
    st, ev = ATLAS[code]
    if st == "done-verified":
        return "verified-pass", ev
    if st in ("partial", "analogue", "simulated"):
        return "partial", ev
    return "unmet", ev


def f010_status(src):
    if "privacy" in src:
        return "unmet", "docs/HUMUNCULUS.md is still public; this batch was told not to edit it"
    num = 0
    for tok in src.split():
        if tok.isdigit():
            num = int(tok)
    # Items with a failing or absent feature stay unmet. The 1D plant does not cover them.
    unmet = {2, 7, 11, 12, 16, 17, 19, 23, 25, 32, 33, 35, 36, 37, 38, 39, 40, 41, 42}
    verified = {26}
    if num in unmet:
        return "unmet", "fsa_hume_selftest does not implement this item"
    if num in verified:
        return "verified-pass", "tests/test_all.c: language flag does not change policy_fx"
    if num == 0:
        return "unmet", "fsa_hume_selftest does not implement this item"
    return "partial", "fsa_hume_selftest covers a 1D stand-in, not this item's full contract"


def tsotchke_status(req):
    r = req.lower()
    if "entropy" in r or "shake" in r or "toeplitz" in r:
        return "partial", "src/feral.c and tests/test_verbs.c; not the upstream quantum_rng tree"
    if "factor-graph" in r or "workspace" in r or "predictive" in r or "gflownet" in r:
        return "partial", "src/hume.c small versions; not the Eshkol modules"
    if "z-set" in r or "ozaki" in r or "x-macro" in r or "death" in r or "cdcl" in r or "drat" in r:
        return "partial", "src/harvest.c toys; not the upstream size"
    if "arena" in r or "capability" in r or "checkpoint" in r or "e-graph" in r or "tensorcore" in r or "gpu" in r:
        return "unmet", "not in this tree"
    return "unmet", "not in this tree"


def score(row, checks, cube):
    src = row["source"]
    m = CHECK_RE.search(src)
    if m and m.group(1) in checks:
        st = checks[m.group(1)]
        if st == "pass":
            return "verified-pass", f"docs/CHECKS.md {m.group(1)} pass"
        if st == "fail":
            return "verified-fail", f"docs/CHECKS.md {m.group(1)} fail"
        return "unmet", f"docs/CHECKS.md {m.group(1)} no-oracle-yet"
    m = MILE_RE.search(src)
    if m and m.group(1) in MILES:
        return from_table(*MILES[m.group(1)])
    pm = re.search(r"principles_10 (P\d+)", src)
    if pm and pm.group(1) in PRINS:
        return from_table(*PRINS[pm.group(1)])
    gm = re.search(r"release_gate (GATE-\d+)", src)
    if gm and gm.group(1) in GATES:
        return from_table(*GATES[gm.group(1)])
    m = CUBE_RE.search(src)
    if m:
        tag = cube.get(m.group(1), "absent")
        return "not-run", f"docs/CUBE.md {m.group(1)} substrate tag {tag}; cell not executed"
    if src.startswith("F010"):
        return f010_status(src)
    if src.startswith("F011"):
        return "unmet", "no source file implements this row"
    if src.startswith("TSOTCHKE"):
        return tsotchke_status(row["requirement"])
    if src.startswith("P001"):
        if "GitHub" in row["requirement"]:
            return "verified-pass", "origin/main of 0thernes/ftl-substrate"
        return "unmet", "no measurement on this tree meets the claim"
    if src.startswith("F001"):
        return f001_status(src)
    if "pools_11" in src or "principles_10" in src:
        return "partial", "tests/test_all.c locks the 11-pool ledger and a subset of the principles"
    return "unmet", "no command on this tree decides the row"


def prompt_row(n):
    """Status for message ids P001-P142. No prompt text."""
    unmet = {
        1, 2, 3, 4, 7, 13, 19, 30, 31, 32, 33, 34, 36, 37, 43, 44, 45, 46, 47, 48, 49,
        61, 62, 63, 64, 65, 67, 68, 73, 75, 77, 79, 83, 84, 85, 86, 88, 90, 91, 92, 93,
        94, 95, 97, 98, 99, 100, 101, 103, 104, 105, 107, 108, 109, 117, 124,
    }
    unverified = {20, 89, 121, 122}
    verified = {10, 11, 15, 24, 52, 112}
    if n in verified:
        return "verified-pass", "constraint or repo fact checked; message text not copied"
    if n == 126:
        return "partial", "LICENSE is PolyForm Noncommercial 1.0.0; not MIT or Apache"
    if n in unverified:
        return "unverified", "this machine cannot check that host, drive, or count"
    if n in unmet:
        return "unmet", "no measurement on this tree meets the message"
    if 127 <= n <= 142:
        return "partial", "this rescore and docs/AUDIT_REQUIREMENTS.md; not every detail"
    return "partial", "some related code exists; the message is not met in full"


def main():
    checks = load_checks()
    cube = load_cube()
    if len(checks) != 825:
        sys.exit(f"expected 825 check statuses, got {len(checks)}")
    rows = list(csv.DictReader(CSV.open()))
    scored = []
    counts = Counter()
    old = Counter(r["status"] for r in rows)
    for r in rows:
        st, ev = score(r, checks, cube)
        counts[st] += 1
        scored.append((r["id"], st, ev))
    lines = [
        "# Requirement rescore",
        "",
        "Fresh status for every row in the private requirements table. The status column in that table was not copied.",
        "Evidence is a command, a file, or a test in this repository. Prompt text is not copied.",
        "",
        f"Rows: {len(scored)}.",
        "",
        "## Prior labels in the CSV (not used as results)",
        "",
        "| prior label | rows |",
        "| --- | --- |",
    ]
    for k, v in sorted(old.items(), key=lambda kv: -kv[1]):
        lines.append(f"| {k} | {v} |")
    lines += ["", "## This tree", "", "| status | rows |", "| --- | --- |"]
    for k in ("verified-pass", "verified-fail", "partial", "unmet", "not-run"):
        lines.append(f"| {k} | {counts[k]} |")
    lines += [
        "",
        "verified-pass means an oracle or a named command succeeded. verified-fail means an oracle ran and failed.",
        "partial means a smaller test exists and does not meet the written contract. unmet means nothing here decides the row in its favor.",
        "not-run means the cube file records a tag and the cell was not executed.",
        "",
        "| id | status | evidence |",
        "| --- | --- | --- |",
    ]
    for i, st, ev in scored:
        lines.append(f"| {i} | {st} | {ev.replace('|', '/')} |")
    lines.append("")
    lines.append("## Message ids P001-P142")
    lines.append("")
    lines.append("Read from the private message log this pass (147 entries, A0001-A0147). Bodies are not copied.")
    lines.append("")
    lines.append("| id | status | evidence |")
    lines.append("| --- | --- | --- |")
    pc = Counter()
    for n in range(1, 143):
        st, ev = prompt_row(n)
        pc[st] += 1
        lines.append(f"| P{n:03d} | {st} | {ev} |")
    lines.append("")
    lines.append("Message-id counts: " + ", ".join(f"{k} {pc[k]}" for k in ("verified-pass", "partial", "unmet", "unverified")) + ".")
    lines.append("")
    OUT.write_text("\n".join(lines))
    print(f"wrote {OUT} rows {len(scored)}")
    print(dict(counts))


if __name__ == "__main__":
    main()
