# A base-32 witness for Wu’s pandigital product conjecture

At base 32, $m=213928707360643366035558$ gives

$$
m(m+1)=45765491832995787098293129321176830261086406922.
$$

The base-32 digits from most to least significant are

```text
1 0 2 3 4 5 6 7 27 22 13 23 14 9 26 31 29 12 28 15 21 11 16 19 30 17 20 25 24 18 8 10
```

Lean verifies `wu_base_thirty_two_witness` under the admitted `allDigits` predicate. The fixed OEIS edition tabulates values through base 29. The [base-30 checkpoint](../pandigital-suffix-and-base-thirty) gives the previous permitted base, and Wu’s obstruction covers base 31. [OEIS A381266](https://oeis.org/A381266)

## Search

A second continuous scan started at the least multiplier that can reach a base-32 pandigital product, 213928707358758997457205. It checked all 121,572,166,345 smaller multipliers passing the digit-sum congruence and found no qualifying value below the witness.


The search considers valid 11-digit prefixes in increasing order. For each prefix it computes the exact interval of multipliers whose product has that prefix. It skips prefixes with repeated digits and restricts multipliers to the two residues modulo 31 that satisfy the digit-sum condition. The two search batches checked a total of 60,723,010,109 residue-eligible multipliers to reach the first witness. The Lean declaration verifies the witness.

To replay the search, compile `scan-pandigital-base.cpp` as `scan-pandigital-base` with a C++20 compiler and link `gmpxx` and `gmp`. Then run the two batches in this directory.

```sh
python3 scan-pandigital-prefixes.py 32 11 0 4096
python3 scan-pandigital-prefixes.py 32 11 779961547842 8192
```

To repeat the continuous minimum scan, compile `verify-base-thirty-two.cpp` with a C++20 compiler and link `gmpxx` and `gmp`. Run it with arguments `32 213928707360643366035558`.

Use the Lean replay command in the base-30 checkpoint, replacing the witness source path with `research/base-thirty-two/WuPandigitalBaseThirtyTwo.lean`.

The proof code and original explanation are available under CC BY 4.0.
