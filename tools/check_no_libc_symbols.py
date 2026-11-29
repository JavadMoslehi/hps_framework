#!/usr/bin/env python3
"""Reject undefined external references in HPS freestanding object files.

An object with zero undefined symbols needs no external functions or variables
to resolve *at that stage*. This is intentionally stricter than a libc-name
denylist; neither a compiler runtime nor a platform API is silently allowed.
It does not certify the final application, other objects, or target ABI.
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


def self_test():
    assert undefined_symbols("00000000 T main\n") == []
    assert undefined_symbols("                 U memcpy\n") == ["memcpy"]
    assert undefined_symbols("probe.o:                 U __udivdi3\n") == ["__udivdi3"]
    assert undefined_symbols("                 w optional_hook\n") == ["optional_hook"]
    print("HPS: no-libc symbol checker self-test passed")
    return 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--nm", help="Target-compatible nm program")
    parser.add_argument("--object", action="append", dest="objects", type=Path,
                        help="Freestanding object to inspect (repeatable)")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()

    if args.self_test:
        return self_test()
    if not args.nm or not args.objects:
        parser.error("--nm and at least one --object are required")

    for obj in args.objects:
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
        if symbols:
            print(f"FAIL: {obj} contains unresolved external symbols:",
                  file=sys.stderr)
            for symbol in symbols:
                print(f"  {symbol}", file=sys.stderr)
            return 1
        print(f"PASS: no external references in {obj}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
