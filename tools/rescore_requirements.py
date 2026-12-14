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
    if m:
        n = int(m.group(1)[1:])
        if n <= 15:
            return "partial", "tests/test_all.c and docs/WORLD.md cover a reduced M001-M015, not the full contract"
        if n <= 30:
            return "partial", "fsa_climb_selftest measured a reduced model; the biological contract is larger"
        return "unmet", "no milestone function past M030"
    m = CUBE_RE.search(src)
    if m:
        tag = cube.get(m.group(1), "absent")
        return "not-run", f"docs/CUBE.md {m.group(1)} substrate tag {tag}; cell not executed"
    if src.startswith("F010"):
        if "privacy" in src:
            return "unmet", "docs/HUMUNCULUS.md is still in the public tree; this batch was told not to edit it"
        return "partial", "fsa_hume_selftest covers a 1D plant; the full item is not that plant"
    if src.startswith("F011"):
        return "unmet", "no source file implements this row"
    if src.startswith("TSOTCHKE"):
        return "partial", "THIRD_PARTY.md and tests cover some reimplementations; not the upstream module"
    if src.startswith("P001"):
        if "GitHub" in row["requirement"]:
            return "verified-pass", "origin/main of 0thernes/ftl-substrate"
        return "unmet", "no measurement on this tree meets the claim"
    if src.startswith("F001"):
        return "partial", "make test runs fsa_atlas_selftest (catalog native 39 of 76); this row has no separate oracle"
    if "pools_11" in src or "principles_10" in src:
        return "partial", "tests/test_all.c locks the 11-pool ledger and a subset of the principles"
    return "unmet", "no command on this tree decides the row"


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
    OUT.write_text("\n".join(lines))
    print(f"wrote {OUT} rows {len(scored)}")
    print(dict(counts))


if __name__ == "__main__":
    main()
