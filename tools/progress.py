#!/usr/bin/env python3
"""Report how close each compiled function is to the original.

Reads objdiff.json and compares instruction text from objdump. Alignment
padding, addresses and relocations are ignored, so "same" means "same code
shape": confirm call targets and data references in objdiff.

Usage (repo root, after ninja):
    python3 tools/progress.py [name-filter]   totals and the mismatch list
    python3 tools/progress.py --summary       totals only
"""
import difflib
import json
import os
import re
import subprocess
import sys

LABEL = re.compile(r"^[0-9a-f]+ <(.+)>:$")
PADDING = re.compile(r"\bnop\b|^xchg\s+ax,ax$")


def mask_linked_addresses(instructions):
    """Hide addresses that are only fixed because the originals are linked.

    Covers switch jump tables and GCC's "is this weak symbol linked in" check.

    The split originals hard-code it (mov ecx,0x52d4b0); our unlinked objects
    hold 0 plus a relocation. Only an address check tests the full 64-bit
    register right after loading a 32-bit constant.
    """
    for i, insn in enumerate(instructions):
        # A switch's jump table address is hard-coded in the originals too
        insn = re.sub(r"^(jmp QWORD PTR \[r\w+\*8\+)0x[0-9a-f]+\]$", r"\g<1>TABLE]", insn)
        instructions[i] = insn
        load_constant = re.match(r"mov e(\w\w),0x[0-9a-f]+$", insn)
        if load_constant:
            test = "test r{0},r{0}".format(load_constant.group(1))
            if test in instructions[i + 1:i + 3]:
                instructions[i] = "mov e{},ADDRESS".format(load_constant.group(1))


def load(path):
    """Return {mangled name: [normalised instructions]} for one object."""
    out = subprocess.run(
        ["objdump", "-d", "--no-show-raw-insn", "-M", "intel", path],
        capture_output=True, text=True, check=True).stdout
    functions, current = {}, None
    for line in out.splitlines():
        label = LABEL.match(line)
        if label:
            if not label.group(1).startswith(".L"):
                current = functions.setdefault(label.group(1), [])
            continue
        if current is None or ":" not in line:
            continue
        insn = line.split(":", 1)[1].split("#")[0].strip()
        insn = re.sub(r"[0-9a-f]+ <[^>]*>", "ADDR", insn)
        insn = re.sub(r"\[rip[+-]0x[0-9a-f]+\]", "[rip]", insn)
        if insn and not PADDING.search(insn):
            current.append(" ".join(insn.split()))
    for instructions in functions.values():
        mask_linked_addresses(instructions)
    return functions


def sizes(paths):
    """Return {mangled name: code size} for the functions in these objects."""
    found = {}
    for start in range(0, len(paths), 200):
        out = subprocess.run(
            ["nm", "-S", "--defined-only", *paths[start:start + 200]],
            capture_output=True, text=True, check=True).stdout
        for line in out.splitlines():
            fields = line.split()
            if len(fields) == 4 and fields[2] in "tTwW":
                found[fields[3]] = int(fields[1], 16)
    return found


def print_totals(units, rows):
    """Matched share of every original function, compiled or not."""
    matched = {name for name, row in rows.items() if row[0] == 1}
    for label, part in (("game code", "/project/Game/"), ("everything", "")):
        paths = [u["target_path"] for u in units
                 if part in u["name"] and os.path.exists(u.get("target_path") or "")]
        total = sizes(paths)
        if not total:
            continue
        done = total.keys() & matched
        done_bytes = sum(total[name] for name in done)
        all_bytes = sum(total.values())
        print(f"{label:>10}: {len(done):6d} / {len(total):6d} functions "
              f"({100 * len(done) / len(total):.2f}%), "
              f"{100 * done_bytes / all_bytes:.2f}% of bytes")


def demangle(names):
    out = subprocess.run(["c++filt"], input="\n".join(names),
                         capture_output=True, text=True, check=True).stdout
    return out.splitlines()


def main():
    wanted = sys.argv[1] if len(sys.argv) > 1 else ""
    summary_only = wanted == "--summary"
    with open("objdiff.json") as f:
        units = json.load(f)["units"]

    rows = {}  # name -> (score, original length, is stub)
    for unit in units:
        target, base = unit.get("target_path"), unit.get("base_path")
        if not (target and base and os.path.exists(target) and os.path.exists(base)):
            continue
        original, ours = load(target), load(base)
        for name in original.keys() & ours.keys():
            a, b = original[name], ours[name]
            score = difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()
            stub = len(b) <= 2 and len(a) > 5
            rows[name] = (score, len(a), stub)

    if not rows:
        sys.exit("No comparable functions. Run ninja first, from the repo root.")

    same = sum(r[0] == 1 for r in rows.values())
    stubs = sum(r[2] for r in rows.values())
    print(f"compared {len(rows)}: same {same}, "
          f"different {len(rows) - same - stubs}, stubs {stubs}")
    print_totals(units, rows)
    if summary_only:
        return
    print()
    print("score  insns  function")
    pretty = dict(zip(rows, demangle(list(rows))))
    for name, (score, size, stub) in sorted(
            rows.items(), key=lambda item: (-item[1][0], item[1][1])):
        if score < 1 and wanted in pretty[name]:
            tag = "stub" if stub else f"{int(score * 100):3d}%"
            print(f"{tag:>5}  {size:5d}  {pretty[name]}")


if __name__ == "__main__":
    main()
