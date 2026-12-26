# Erdős problem #310 — exact finite B_N(alpha) for alpha=1/2,1/3,1/4, N<=28

**Finite partial result only.** This package does not solve Erdős problem
#310 (already proved, below), claims no uniform bound, and is not
prize-eligible. It tabulates exact finite values.

## Problem and prior work (declared)

#310 (Erdős–Graham): for every alpha>0 there is B(alpha) such that every
A subset [1..N] with |A| >= alpha N contains a nonempty S subset A whose
reciprocal sum is a/b with 1<=a<=b<=B(alpha). Bloom proved the related
density conjecture; Liu–Sawhney (2024) proved b <= exp(O(1/alpha)) for
alpha <= 1/2, with sharp dependence. No Erdős Problem a Day submission
and no Zenodo/DataCite December 2026 exact finite table for #310 was
located in searches on 2026-12-26 (OEIS: no matching sequence located by
description, hence no b-file/Links match; a negative search, not a
priority proof).

## Result

B_N(alpha) = least b such that every A subset [1..N] with
|A| >= ceil(alpha N) contains a nonempty S subset A with reciprocal sum
in (0,1] of reduced denominator at most b. Exact values for
alpha = 1/2, 1/3, 1/4 and N = 1..28 are in `data/b_table.csv`, with a
witness A attaining each value. Headline values at N=28:
B_28(1/2)=14, B_28(1/3)=18, B_28(1/4)=22. (B_N(alpha) is not monotone
in N in the table, e.g. B_23(1/2)=11 < B_24(1/2)=13.)

## Method

Exact SOS DP over masks of [1..N] (`code/compute_b.c`, nice -n 10):
best[mask] = minimum reduced denominator of a nonempty submask with
reciprocal sum in (0,1], initialised by exact integer arithmetic over
L=lcm(1..N) (denominators capped at 254, far above every tabulated B),
then subset-minimum DP; B_N(alpha) is the maximum of best[A] over
|A| >= ceil(alpha N).

## Verification (adversarial)

`code/verify_b.py` (log `logs/verify_b.log`, PASS):
1. Independent brute force over all A (exact Fraction subset
   enumeration) reproduces B_N(alpha) for N <= 14, all three alpha.
2. Every witness A in the table has |A| >= ceil(alpha N) and its
   minimum reduced denominator, recomputed by Fraction subset
   enumeration, equals the tabulated B.
3. Negative control (tampered B) is detected.

## Reproduce

    ./run.sh

Requires gcc and python3. Recomputes the table (N=28 uses about 2 GB
for the mask arrays) and verifies.
