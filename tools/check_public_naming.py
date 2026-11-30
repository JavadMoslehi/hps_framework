#!/usr/bin/env python3
"""Check the enforceable subset of NC-001 in HPS public headers.

This structural preflight deliberately does not claim to parse all of C.
Compiler-based tests and API review remain mandatory.
"""

import argparse
import re
import sys
from pathlib import Path


TYPE_PATTERN = re.compile(
    r"\btypedef\s+(struct|enum|union)\s+(\w+)\s*\{[^}]*\}\s*(\w+)\s*;",
    re.DOTALL,
)
CALLBACK_PATTERN = re.compile(
    r"\btypedef\s+[^;]*?\(\s*\*\s*(\w+)\s*\)\s*\([^;]*?\)\s*;",
    re.DOTALL,
)
DEFINE_PATTERN = re.compile(r"^\s*#\s*define\s+(\w+)", re.MULTILINE)


def check_header(path):
    source = path.read_text(encoding="utf-8")
    issues = []
    matched = 0
    tag_suffix = {"struct": "_s", "union": "_u", "enum": "_e"}
    for kind, tag, alias in TYPE_PATTERN.findall(source):
        matched += 1
        if not tag.startswith("hps_") or not tag.endswith(tag_suffix[kind]):
            issues.append(f"{path}: {kind} tag '{tag}' violates NC-001")
        if not alias.startswith("hps_") or not alias.endswith("_t"):
            issues.append(f"{path}: public typedef '{alias}' violates NC-001")

    for name in CALLBACK_PATTERN.findall(source):
        matched += 1
        if not name.startswith("hps_") or not name.endswith("_fn_t"):
            issues.append(f"{path}: function pointer '{name}' violates NC-001")

    # bool/true/false are standard-compatibility shims in strict legacy C90.
    # They are not newly invented HPS macros and are explicitly exempt.
    for name in DEFINE_PATTERN.findall(source):
        if not name.startswith("HPS_") and name not in {"bool", "true", "false"}:
            issues.append(f"{path}: macro '{name}' violates NC-001")
    return matched, issues


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--include", type=Path, required=True,
                        help="Public include/hps directory")
    args = parser.parse_args()

    if not args.include.is_dir():
        parser.error(f"Public header directory not found: {args.include}")
    headers = sorted(p for p in args.include.rglob("*.h")
                     if "detail" not in p.relative_to(args.include).parts)
    if not headers:
        print("FAIL: No public HPS headers found", file=sys.stderr)
        return 1

    matched = 0
    issues = []
    for path in headers:
        count, errors = check_header(path)
        matched += count
        issues.extend(errors)
    if matched == 0:
        print("FAIL: No public typedef declarations were checked",
              file=sys.stderr)
        return 1
    if issues:
        print("\n".join(issues), file=sys.stderr)
        return 1
    print(f"PASS: NC-001 checked {len(headers)} headers and "
          f"{matched} public type declarations")
    return 0


if __name__ == "__main__":
    sys.exit(main())
