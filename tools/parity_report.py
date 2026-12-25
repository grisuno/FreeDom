#!/usr/bin/env python3
"""The parity score as a release publishes it and as CI holds it (spec/parity.md, "Published score").

  parity_report.py gate    BASE.tsv NOW.tsv         exit 1 when a page, or the whole, got worse
  parity_report.py publish NOW.tsv OUT.md VERSION   the table a release carries
"""
import statistics
import subprocess
import sys

PAGE_SLACK = 0.50    # antialiasing and font hinting move a page this much between runs of one build
ACCEPTED = "tests/parity/accepted.tsv"
TOTAL_SLACK = 0.02   # of the whole


def load(path):
    rows = {}
    for line in open(path, encoding="utf-8"):
        name, score = line.rstrip("\n").split("\t")
        rows[name] = float(score)
    return rows


def accepted():
    """Pages whose distance grew because they became more correct: name, the score accepted, why."""
    rows = {}
    try:
        for line in open(ACCEPTED, encoding="utf-8"):
            if line.strip() and not line.startswith("#"):
                name, score, _why = line.rstrip("\n").split("\t")
                rows[name] = float(score)
    except FileNotFoundError:
        pass
    return rows


def gate(base_path, now_path):
    base, now, ok = load(base_path), load(now_path), accepted()
    bad = [f"{n}: no longer renders (was {base[n]:.2f})" for n in sorted(base.keys() - now.keys())]
    both = base.keys() & now.keys()
    bad += [f"{n}: {base[n]:.2f} -> {now[n]:.2f}" for n in sorted(both) if now[n] - max(base[n], ok.get(n, 0.0)) > PAGE_SLACK]
    was, is_ = sum(base[n] for n in both), sum(now[n] for n in both)
    if is_ > was * (1 + TOTAL_SLACK):
        bad.append(f"total of the {len(both)} pages in both: {was:.2f} -> {is_:.2f}")
    print(f"parity: {len(now)} pages, total {sum(now.values()):.2f}; same pages before {was:.2f}, now {is_:.2f}")
    for line in bad:
        print("  worse: " + line)
    return 1 if bad or not now else 0


def publish(now_path, out_path, version):
    now = load(now_path)
    try:
        firefox = subprocess.run(["firefox", "--version"], capture_output=True, text=True, timeout=60).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        firefox = ""
    values = sorted(now.values())
    lines = ["# Render parity with Firefox", "",
             "Structural distance between Freedom's and Firefox's render of the same frozen page: 0 is identical, lower",
             "is better (`spec/parity.md` says what it measures and what it does not). Written by `make parity-publish`.", "",
             "| Version | Pages | Total | Mean | Median | Worst | Pages at 0.50 or less | Reference |",
             "| :-- | --: | --: | --: | --: | --: | --: | :-- |",
             f"| {version} | {len(now)} | {sum(values):.2f} | {statistics.mean(values):.2f} | {statistics.median(values):.2f} "
             f"| {values[-1]:.2f} | {sum(1 for v in values if v <= 0.5)} | {firefox or 'Firefox'} |", "",
             "The corpus grows: compare totals only between versions with the same number of pages.", "",
             "| Page | Score |", "| :-- | --: |"]
    lines += [f"| {n} | {s:.2f} |" for n, s in sorted(now.items(), key=lambda kv: (-kv[1], kv[0]))]
    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print(f"wrote {out_path}: {len(now)} pages, total {sum(values):.2f}")
    return 0


def main():
    if len(sys.argv) == 4 and sys.argv[1] == "gate":
        return gate(sys.argv[2], sys.argv[3])
    if len(sys.argv) == 5 and sys.argv[1] == "publish":
        return publish(*sys.argv[2:5])
    print(__doc__, file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(main())
