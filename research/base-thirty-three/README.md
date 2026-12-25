# A base-33 witness for Wu’s pandigital product conjecture

At base 33, $m=1979886646644898338439280$ gives

$$
m(m+1)=3919951133562780533022933754518150772924585357680.
$$

The base-33 digits from most to least significant are

```text
1 0 2 3 4 5 6 7 16 14 28 25 23 26 19 29 17 13 15 12 8 30 22 18 32 9 21 20 27 31 10 11 24
```

Lean verifies `wu_base_thirty_three_witness` using the admitted `allDigits` predicate. The ordered prefix search first found this witness in its third batch, after 184,363,251,914 residue checks across all three batches. Every qualifying product has 33 distinct digits and its multiplier is congruent to 15 or 16 modulo 32. [OEIS A381266](https://oeis.org/A381266)

## Minimum scan

A separate continuous exact-arithmetic scan started at 1979886646639159770448926, the least
multiplier whose product can reach the smallest base-33 pandigital number.
It checked all 358,660,499,397 smaller multipliers satisfying the digit-sum
congruence and found no qualifying value below the witness. This establishes
the minimum computationally. The Lean declaration verifies existence.

Compile `verify-base-thirty-three.cpp` with a C++20 compiler linked against
`gmpxx` and `gmp`. Run the executable with arguments `33 1979886646644898338439280`.

## Replay

Compile `scan-pandigital-base.cpp` as `scan-pandigital-base` with a C++20 compiler and link `gmpxx` and `gmp`. Run the three batches in this directory.

```sh
python3 scan-pandigital-prefixes.py 33 11 0 2048
python3 scan-pandigital-prefixes.py 33 11 2468628254695 2048
python3 scan-pandigital-prefixes.py 33 11 5130367933615 2048
```

Use the Lean replay command in the [base-30 checkpoint](../pandigital-suffix-and-base-thirty), replacing the witness source path with `research/base-thirty-three/WuPandigitalBaseThirtyThree.lean`.

The proof code and original explanation are available under CC BY 4.0.
