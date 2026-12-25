# A base-30 witness for Wu’s pandigital product conjecture

At base 30, $m=2622801337455785781428$ gives

$$
m(m+1)=6879086855759858683040259818361388375500612.
$$

The base-30 digits from most to least significant are

```text
1 0 2 3 4 5 6 13 28 7 21 15 22 8 9 18 19 11 14 26 29 16 24 25 27 17 23 10 20 12
```

Lean verifies `wu_base_thirty_witness` with the admitted `allDigits` predicate. It also verifies the existence witnesses in the fixed OEIS edition for all permitted bases from 24 through 29. This extends AlyciaBHZ’s finite-existence checkpoint for Wu’s conjecture. [OEIS A381266](https://oeis.org/A381266) [Earlier Lean checkpoint](https://github.com/lean4human/L4H-20261224-210131-062C-WuPandigitalProductConjecture/issues/2)

A separate exact-arithmetic scan checked 27,497,616,955 multipliers below this witness satisfying the digit-sum congruence. Its lower endpoint is 2622801337057070335586, the first multiplier whose product reaches the smallest base-30 pandigital number. Grouping digits in triples rejects repeated digits. The scan fully expands each surviving product using GMP. It verifies the minimum computationally. The Lean theorem verifies existence.

## A modular root for each suffix ending in zero

Fix a base $b\ge2$. A suffix $bq$ modulo $b^{k+1}$ can be prescribed for a multiplier $m=bx$ ending in zero. The map $x\mapsto x(bx+1)$ is a permutation modulo $b^k$. The difference at $x,y$ is $(x-y)(b(x+y)+1)$, and the second factor is coprime to $b^k$. Hence each prescribed suffix ending in zero has exactly one such root modulo $b^{k+1}$.

For $b$ even the full digit-sum congruence modulo $b-1$ holds at $m\equiv0$. For $b=4h+1$ it holds at $m\equiv2h$. The Chinese remainder theorem combines this congruence with the prescribed suffix. Lean checks both results in `WuPandigitalSuffix.lean`. The remaining general step is to obtain a product of exactly $b$ digits.

## Replay

With the topic's pinned Lake dependencies available, run from the repository root.

```sh
repo=$(pwd)
work=$(mktemp -d)
cd lean/environment
lake env sh -c '
  export LEAN_PATH="$1:$LEAN_PATH"
  lean --trust=0 --root="$2/lean/targets/proposition" -o "$1/Target.olean" "$2/lean/targets/proposition/Target.lean" &&
  lean --trust=0 --root="$2/research/pandigital-suffix-and-base-thirty" "$2/research/pandigital-suffix-and-base-thirty/WuPandigitalWitnesses.lean" &&
  lean --trust=0 --root="$2/research/pandigital-suffix-and-base-thirty" "$2/research/pandigital-suffix-and-base-thirty/WuPandigitalSuffix.lean"
' sh "$work" "$repo"
```

To repeat the independent minimum scan, compile `verify-base-thirty.cpp` with a C++20 compiler and link `gmpxx` and `gmp`. Run the executable with arguments `30 2622801337455785781428`.

The proof code and original explanation are available under CC BY 4.0.
