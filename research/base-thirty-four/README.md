# The least base-34 witness for Wu’s pandigital product conjecture

At base 34, $m=18612071513528039306723160$ gives $m(m+1)=346409206024681919846091635348198348973616187108760$.
Its digits from most to least significant are

```text
1 0 2 3 4 5 6 7 9 22 13 12 23 26 19 32 30 24 33 28 11 16 15 10 25 21 31 29 27 17 14 18 20 8
```

Lean verifies `wu_base_thirty_four_witness` against the admitted `allDigits`
predicate. The ordered prefix search found the witness after 917 prefix
intervals and 499,803,170,497 residue checks. An independent continuous scan establishes that this witness is the
smallest base-34 multiplier.

## Minimum scan

The scan starts at 18612071513520834997157339, the least multiplier whose product can reach
the smallest base-34 pandigital number. It checks all 873,249,644,341 smaller multipliers
satisfying the digit-sum congruence. Of these, 72,080,198,313 pass the six-digit filter
and 1,302,141,961 pass the twelve-digit filter. None of the remaining smaller multipliers
passes the full digit test. The minimum exclusion is an exact C++ computation. Lean
verifies attainment at the reported minimum.

Compile `verify-base-thirty-four.cpp` with a C++20 compiler linked against `gmpxx`
and `gmp`, then replay the independent scan.

```sh
c++ -O3 -std=c++20 verify-base-thirty-four.cpp -lgmpxx -lgmp -o verify-base-thirty-four
./verify-base-thirty-four 34 18612071513528039306723160
```

The tab-separated output gives the base, interval start, witness, shared prefix length,
checked residue candidates, six-digit survivors and twelve-digit survivors.

## Replay

Compile `scan-pandigital-base.cpp` as `scan-pandigital-base` with a C++20
compiler linked against GMP and its C++ bindings. Run the prefix search in
this directory.

```sh
python3 scan-pandigital-prefixes.py 34 11 0 1024
```

Use the [base-30 Lean replay](../pandigital-suffix-and-base-thirty), with
`research/base-thirty-four/WuPandigitalBaseThirtyFour.lean` as the witness path.

The original proof code and explanation are available under CC BY 4.0.
[OEIS A381266](https://oeis.org/A381266)
