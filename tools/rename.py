#!/usr/bin/env python3
"""Rename symbols across the project from a committed map (docs/core.md row 20).

The map, `config/GVLE69/renames.txt` by default, holds one rename per line, `old new`, with `#` comments.
Every run applies the whole map, so it can be replayed: an entry already applied in `symbols.txt` is
skipped there, and the old name is still rewritten in any file that uses it, such as a unit from a branch
merged after the rename. Later lines may rename a name an earlier line gave (`A B`, then `B C`).

What it rewrites:
- the symbol's name in `config/GVLE69/symbols.txt`;
- whole-word uses in `src/`, `include/`, `docs/`, `tools/`, `configure.py` and `README.md`.

A name inside a path (`Game/<name>.cpp`) or followed by a source extension is a unit name, not a use of the
symbol, and is left alone: units keep their names. `.agents/` and `.claude/` are not rewritten; uses there
are listed for a manual edit.

It refuses, and writes nothing, when:
- `config.yml` lists the old name (that file is never edited);
- the new name looks auto-generated (`fn_`, `lbl_`...), since dtk regenerates those and reverts it;
- the new name is already a different symbol, or neither name is in `symbols.txt`;
- the map renames one name twice or gives one new name to two symbols.

Afterwards run `ninja`, then `build/tools/objdiff-cli report generate --config functionRelocDiffs=all -o <file>`
and check that nothing dropped below 100% (docs/workflow.md section 3).

Usage: `python3 tools/rename.py [-n] [--check] [--map FILE]`. `-n` shows what would change; `--check`
exits 1 if a mapped old name is still used anywhere (after a merge).
"""

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config" / "GVLE69"
SCAN_DIRS = ["src", "include", "docs", "tools"]
SCAN_FILES = ["configure.py", "README.md"]
REPORT_DIRS = [".agents", ".claude"]
TEXT_EXT = {".c", ".cpp", ".h", ".hpp", ".inc", ".s", ".md", ".py", ".txt", ".yml", ".json"}

IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*$")
NEW_NAME = re.compile(r"[A-Za-z_.][A-Za-z0-9_.$]*$")
AUTO_NAME = re.compile(r"(fn|lbl|jumptable|jtbl|gap|switch|auto)_[0-9A-Fa-f]")


def fail(msg):
    sys.exit(f"rename: {msg}")


def load_map(path):
    entries = []
    for n, line in enumerate(path.read_text().splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) != 2:
            fail(f"{path.name}:{n}: expected 'old new', got {line!r}")
        old, new = parts
        if not IDENT.match(old):
            fail(f"{path.name}:{n}: old name {old!r} is not an identifier")
        if not NEW_NAME.match(new):
            fail(f"{path.name}:{n}: new name {new!r} is not a valid symbol name")
        if AUTO_NAME.match(new):
            fail(f"{path.name}:{n}: new name {new!r} looks auto-generated; dtk would revert it")
        entries.append((old, new, n))
    return entries


def resolve(entries):
    """Compose the map into old -> final name, following chains (A B, then B C)."""
    seen_old, seen_new = {}, {}
    for old, new, n in entries:
        if old in seen_old:
            fail(f"line {n}: {old} is renamed twice (also line {seen_old[old]})")
        if new in seen_new:
            fail(f"line {n}: {new} is given twice (also line {seen_new[new]})")
        seen_old[old], seen_new[new] = n, n
    step = {old: new for old, new, _ in entries}
    final = {}
    for old in step:
        name, hops = old, 0
        while name in step:
            name = step[name]
            hops += 1
            if hops > len(step):
                fail(f"the map renames {old} in a cycle")
        final[old] = name
    return final


def plan_symbols(final, sym_text):
    names = [line.split(" = ", 1)[0] for line in sym_text.splitlines() if " = " in line]
    present = set(names)
    targets = set(final.values())
    for old, new in final.items():
        if old in present and new in present and old != new:
            fail(f"{new} is already a symbol; can't rename {old} to it")
        if old not in present and new not in present and old not in targets:
            fail(f"neither {old} nor {new} is in symbols.txt")
    out, count = [], 0
    for line in sym_text.splitlines(keepends=True):
        name, sep, rest = line.partition(" = ")
        if sep and name in final:
            line = final[name] + sep + rest
            count += 1
        out.append(line)
    return "".join(out), count


def use_pattern(names):
    alt = "|".join(sorted((re.escape(n) for n in names), key=len, reverse=True))
    # Not part of a longer word or a path, and not a unit file name. A `\n` or `\t` escape before the name
    # (an `__asm__` label, "\nfn_X:") still counts as a boundary.
    return re.compile(rf"(?:(?<![\w/])|(?<=\\[nt]))({alt})(?![\w]|\.(?:c|cpp|s|o|h)\b)")


def text_files(dirs, files):
    self_path = Path(__file__).resolve()
    for d in dirs:
        base = ROOT / d
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*")):
            if p.is_file() and p.suffix in TEXT_EXT and "__pycache__" not in p.parts and p.resolve() != self_path:
                yield p
    for f in files:
        p = ROOT / f
        if p.is_file():
            yield p


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--map", type=Path, default=CONFIG / "renames.txt")
    ap.add_argument("-n", "--dry-run", action="store_true", help="show what would change, write nothing")
    ap.add_argument("--check", action="store_true", help="exit 1 if a mapped old name is still used")
    args = ap.parse_args()

    if not args.map.is_file():
        fail(f"no map at {args.map}")
    final = resolve(load_map(args.map))
    if not final:
        print("rename: the map is empty")
        return 0

    config_yml = (CONFIG / "config.yml").read_text()
    for old in final:
        if re.search(rf"(?<![\w/]){re.escape(old)}(?!\w)", config_yml):
            fail(f"config.yml lists {old}; it is never edited, so {old} can't be renamed")

    sym_path = CONFIG / "symbols.txt"
    sym_old = sym_path.read_text()
    sym_new, sym_count = plan_symbols(final, sym_old)

    pat = use_pattern(final)
    changes, uses = [], {}
    for p in text_files(SCAN_DIRS, SCAN_FILES):
        text = p.read_text(errors="surrogateescape")
        hits = pat.findall(text)
        if not hits:
            continue
        for h in hits:
            uses[h] = uses.get(h, 0) + 1
        changes.append((p, pat.sub(lambda m: final[m.group(1)], text), len(hits)))
    manual = [(p, len(pat.findall(p.read_text(errors="surrogateescape")))) for p in text_files(REPORT_DIRS, [])]
    manual = [(p, n) for p, n in manual if n]

    if args.check:
        left = [p for p, _, _ in changes] + ([sym_path] if sym_count else [])
        for p in left:
            print(f"old name still used: {p.relative_to(ROOT)}")
        return 1 if left else 0

    for old, new in final.items():
        print(f"{old} -> {new}: {uses.get(old, 0)} uses")
    print(f"symbols.txt: {sym_count} renamed; {len(changes)} files, {sum(n for _, _, n in changes)} uses")
    for p, n in manual:
        print(f"not rewritten, edit by hand: {p.relative_to(ROOT)} ({n})")
    if args.dry_run:
        for p, _, n in changes:
            print(f"  {p.relative_to(ROOT)} ({n})")
        return 0

    if sym_count:
        sym_path.write_text(sym_new)
    for p, text, _ in changes:
        p.write_text(text, errors="surrogateescape")
    return 0


if __name__ == "__main__":
    sys.exit(main())
