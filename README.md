# Wu’s conjecture on bases admitting a product of consecutive integers that uses every digit once

## Original statement

Let $n\ge 2$ be an integer. A positive integer $m$ qualifies if the ordinary base-$n$ expansion of $m(m+1)$ contains every digit $0,1,\ldots,n-1$ exactly once. Let $a(n)$ be the least such $m$, or $0$ if no such $m$ exists.

Is $a(n)=0$ if and only if $n\equiv3\pmod 4$ for every integer base $n\ge2$? Equivalently, does every other base admit a positive qualifying $m$?

## Source or original work

Chai Wah Wu proved the obstruction and proposed the full equivalence in March 2025 in the entry by Daniel Mondot and Ali Sada.

## Definitions and assumptions

Use ordinary positional notation without leading zeros. Every digit from zero through the base minus one must appear once. A zero table entry signifies nonexistence.

[Portal preparation and Lean input](lean/preparation/portal-publication/README.md)

## Original paper

Products of consecutive integers using every digit once, including zero

https://raw.githubusercontent.com/oeis/oeisdata/9b59c758280f870fb681f548fc4827e5ee2fc91c/seq/A381/A381266.seq

Paper 6b2d50ef2bb559634f6937d8 / 3 / root

SHA-256: f563569260a4ebfbe4bc3f01279781c140cee3e9cfe60a958421c96bf0695c8d

OEIS A381266, revision twenty-seven, lines five through twelve, definition on line five and Wu’s conjecture on line twelve. The offset on line forty-five starts the sequence at base two.

%N A381266 a(n) = least positive integer m such that when m*(m+1) is written in base n, it contains every single digit exactly once, or 0 if no such number exists.
%C A381266 It appears that for each base of the form 4k+3, no number can be found that satisfies the requirement.
%C A381266 From _Chai Wah Wu_, Mar 13 2025: (Start)
%C A381266 The above observation is true.
%C A381266 Theorem: if n==3 (mod 4), then a(n) = 0.
%C A381266 Proof: Since n^a == 1 (mod n-1), k == the digit sum of k in base n (mod n-1). Thus for a number k with every digit exactly once, k == n(n-1)/2 (mod n-1).
%C A381266 Suppose n==3 (mod 4), i.e. n=2q+1 for some odd q. Then n(n-1)/2 = 2q^2+q. Since n-1 = 2q, this means that n(n-1)/2 == q (mod n-1). As q is odd, m(m+1) is even and n-1 is even, this implies that m(m+1) <> q (mod n-1) and thus m(m+1) is not a number with every digit exactly once and the proof is complete.
%C A381266 Conjecture: a(n) = 0 if and only if n==3 (mod 4).
