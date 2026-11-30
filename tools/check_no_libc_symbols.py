#!/usr/bin/env python3
"""Reject unresolved external references in HPS freestanding object files.

By default, require each object to have NO undefined symbols. With --group,
allow only hps_* references resolved by a definition in the supplied group.
Neither libc, compiler-runtime symbols, nor platform APIs are whitelisted.
The group check is useful for freestanding modules depending on other HPS
modules; it is NOT a substitute for a final target-specific link audit.
"""

import argparse
import subprocess
import sys
from pathlib import Path


def undefined_symbols(nm_output):
    """Parse GNU/LLVM nm -u output (with or without object labels)."""
    symbols = []
    for line in nm_output.splitlines():
        fields = line.strip().split()
        if len(fields) >= 2 and fields[-2] in ("U", "w", "v"):
            symbols.append(fields[-1])
    return symbols


def defined_symbols(nm_output):
    """Extract exported global/weak definitions from GNU/LLVM nm output."""
    symbols = set()
    for line in nm_output.splitlines():
        fields = line.strip().split()
        if len(fields) >= 2 and fields[-2] in (
                "T", "D", "B", "R", "C", "W", "V", "G", "S",
                "t", "d", "b", "r", "s"):
            symbols.add(fields[-1])
    return symbols


def unresolved_group_symbols(references, definitions):
    """Only HPS-owned, group-defined references may cross object boundaries."""
    return sorted(symbol for symbol in references
                  if not (symbol.startswith("hps_") and
                          symbol in definitions))


def self_test():
    assert undefined_symbols("00000000 T main\n") == []
    assert undefined_symbols("                 U memcpy\n") == ["memcpy"]
    assert undefined_symbols("probe.o:                 U __udivdi3\n") == ["__udivdi3"]
    assert undefined_symbols("                 w optional_hook\n") == ["optional_hook"]
    assert defined_symbols("0000 T hps_memory_copy\n") == {"hps_memory_copy"}
    assert unresolved_group_symbols(["hps_memory_copy"],
                                    {"hps_memory_copy"}) == []
    assert unresolved_group_symbols(["memcpy", "__udivdi3", "hps_missing"],
                                    {"memcpy"}) == ["__udivdi3", "hps_missing", "memcpy"]
    print("HPS: no-libc symbol checker self-test passed")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--nm", help="Target-compatible nm program")
    parser.add_argument("--object", action="append", dest="single_objects", type=Path,
                        help="Freestanding object to inspect (repeatable)")
    parser.add_argument("--objects", nargs="+", dest="multiple_objects", type=Path,
                        help="Freestanding objects expanded from a CMake OBJECT target")
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument("--group", action="store_true",
                        help="Resolve only group-defined hps_* references")
    args = parser.parse_args()

    if args.self_test:
        return self_test()
    objects = (args.single_objects or []) + (args.multiple_objects or [])
    if not args.nm or not objects:
        parser.error("--nm and at least one object are required")

    unresolved = []
    definitions = set()
    for obj in objects:
        if not obj.is_file():
            print(f"FAIL: Missing freestanding object: {obj}", file=sys.stderr)
            return 1
        try:
            result = subprocess.run([args.nm, "-u", str(obj)],
                                    capture_output=True, text=True, check=False)
        except OSError as exc:
            print(f"FAIL: Cannot run nm: {exc}", file=sys.stderr)
            return 1
        if result.returncode != 0:
            print(f"FAIL: nm failed on {obj}: {result.stderr}", file=sys.stderr)
            return 1
        symbols = undefined_symbols(result.stdout)
        if args.group:
            unresolved.extend(symbols)
            try:
                defined = subprocess.run(
                    [args.nm, "--extern-only", "--defined-only", str(obj)],
                    capture_output=True, text=True, check=False)
            except OSError as exc:
                print(f"FAIL: Cannot run nm: {exc}", file=sys.stderr)
                return 1
            if defined.returncode != 0:
                print(f"FAIL: nm definitions failed on {obj}: "
                      f"{defined.stderr}", file=sys.stderr)
                return 1
            definitions.update(defined_symbols(defined.stdout))
        elif symbols:
            print(f"FAIL: {obj} contains unresolved external symbols:",
                  file=sys.stderr)
            for symbol in symbols:
                print(f"  {symbol}", file=sys.stderr)
            return 1
        if not args.group:
            print(f"PASS: no external references in {obj}")
    if args.group:
        missing = unresolved_group_symbols(unresolved, definitions)
        if missing:
            print("FAIL: freestanding object group has external references:",
                  file=sys.stderr)
            for symbol in missing:
                print(f"  {symbol}", file=sys.stderr)
            return 1
        print(f"PASS: {len(objects)} freestanding objects resolve internally "
              "with no libc/platform/runtime dependencies")
    return 0


if __name__ == "__main__":
    sys.exit(main())
