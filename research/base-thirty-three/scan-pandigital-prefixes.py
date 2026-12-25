"""Scan consecutive products in the first legal base-n prefix intervals."""
from itertools import permutations
from math import isqrt
from pathlib import Path
import re
import subprocess
import sys

def first_possible(product):
    floor = (isqrt(4 * product + 1) - 1) // 2
    return floor + int(floor * (floor + 1) < product)


def prefix_value(digits, base):
    number = 0
    for digit in digits:
        number = number * base + digit
    return number


def main():
    if len(sys.argv) != 5:
        raise SystemExit("usage: scan-pandigital-prefixes.py base depth covered_offset prefix_budget")
    base, depth, initial_offset, budget = map(int, sys.argv[1:])
    if not 30 <= base <= 38 or base % 4 == 3 or not 1 <= depth <= base:
        raise SystemExit("expected an allowed base 30 through 38 and a valid prefix depth")
    folder = Path(__file__).resolve().parent
    first_product = prefix_value([1, 0, *range(2, base)], base)
    first_root = first_possible(first_product)
    suffix_scale = base ** (base - depth)
    start_product = (first_root + initial_offset) * (first_root + initial_offset + 1)
    start_prefix = start_product // suffix_scale
    first_digit_scale = base ** (depth - 1)
    leading_start = max(1, start_prefix // first_digit_scale)
    processed = 0
    total = 0
    for lead in range(leading_start, base):
        # Skip all leading blocks lying entirely before the reported search frontier.
        remaining_digits = [digit for digit in range(base) if digit != lead]
        for rest in permutations(remaining_digits, depth - 1):
            digits = (lead, *rest)
            code = prefix_value(digits, base)
            if code < start_prefix:
                continue
            lo = max(first_possible(code * suffix_scale), first_root + initial_offset)
            hi = first_possible((code + 1) * suffix_scale)
            if hi <= lo:
                continue
            result = subprocess.run(
                [str(folder / "scan-pandigital-base"), str(base), str(lo - first_root), str(hi - lo)],
                text=True, capture_output=True, check=False,
            )
            if result.returncode not in (0, 2):
                raise RuntimeError(result.stderr + result.stdout)
            count = re.search(r"checked=(\d+)", result.stdout)
            if count is None:
                raise RuntimeError(result.stdout)
            total += int(count[1])
            processed += 1
            print(digits, result.stdout.strip().replace("\n", " "), flush=True)
            if result.returncode == 0:
                print(f"found after {processed} intervals and {total} residue checks")
                return
            if processed == budget:
                print(f"no witness after {processed} intervals and {total} residue checks")
                print(f"next_offset={hi - first_root}")
                return


if __name__ == "__main__":
    main()
