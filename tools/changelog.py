#!/usr/bin/env python3
"""Release notes from git: what was committed between each tag and the one before it (make changelog).

Each release also says how many files of source, and how many regenerated artifacts, it touched.
Usage: changelog.py [--last]
"""
import re
import subprocess
import sys

GENERATED = re.compile(r"^(readmenator|KNOWLEDGE_BASE|\.readmenator|CHANGELOG\.md$|docs/RELEASES\.md$|version\.json$)")


def git(*args):
    return subprocess.run(("git",) + args, capture_output=True, text=True, check=True).stdout


def section(name, date, old, new):
    lines = [f"## {name}" + (f" ({date})" if date else ""), ""]
    rows = git("log", "--no-merges", "--format=%h%x09%s", f"{old}..{new}" if old else new).splitlines()
    for row in rows:
        sha, subject = row.split("\t", 1)
        lines.append(f"- {subject} ({sha})")
    if not rows:
        lines.append("- No commits.")
    if old:
        files = git("diff", "--name-only", old, new).splitlines()
        source = sum(1 for f in files if not GENERATED.match(f))
        lines += ["", f"_{source} source files, {len(files) - source} regenerated._"]
    return "\n".join(lines + [""])


def version(row):
    return tuple(int(n) for n in row[0].lstrip("v").split("."))


def main():
    tags = [r.split("\t") for r in git("for-each-ref", "--format=%(refname:short)%09%(creatordate:short)", "refs/tags").splitlines()]
    tags = sorted((t for t in tags if re.fullmatch(r"v?\d+(\.\d+)+", t[0])), key=version, reverse=True)
    out = ["# Changelog", "", "Commit subjects between tags, by `make changelog`.", ""]
    if tags and git("rev-list", "--count", f"{tags[0][0]}..HEAD").strip() != "0":
        out.append(section("Unreleased", "", tags[0][0], "HEAD"))
    for i, (tag, date) in enumerate(tags):
        out.append(section(tag, date, tags[i + 1][0] if i + 1 < len(tags) else None, tag))
        if "--last" in sys.argv:
            break
    print("\n".join(out).rstrip())


if __name__ == "__main__":
    main()
