#!/usr/bin/env python3
"""Adversarial verification, independent of the C SOS-DP.
1. Brute force over all A (exact Fraction subset enumeration) for N<=14,
   alpha=1/2,1/3,1/4, compared with data/b_table.csv.
2. Every witness A in the table: |A|>=ceil(alpha N) and the minimum
   reduced denominator over nonempty S subset A with sum in (0,1],
   recomputed by Fraction subset enumeration, equals tabulated B.
3. Negative control: a tampered B value is detected."""
import csv, itertools, math, sys
from fractions import Fraction

def best(A):
    b = 10**9
    for r in range(1, len(A) + 1):
        for S in itertools.combinations(A, r):
            s = sum(Fraction(1, n) for n in S)
            if s <= 1:
                b = min(b, s.denominator)
    return b

rows = list(csv.DictReader(open("data/b_table.csv")))
ok = True
for N in range(1, 15):
    for an, ad in [(1, 2), (1, 3), (1, 4)]:
        m = math.ceil(an * N / ad)
        brute = max(best(A) for A in itertools.combinations(range(1, N + 1), m))
        row = [r for r in rows if int(r['N']) == N and int(r['alpha_num']) == an
               and int(r['alpha_den']) == ad][0]
        match = brute == int(row['B'])
        print(f"brute N={N} alpha={an}/{ad}: B={brute} match={match}")
        ok &= match
for row in rows:
    A = [int(x) for x in row['witness_A'].split()]
    N, an, ad = int(row['N']), int(row['alpha_num']), int(row['alpha_den'])
    assert all(1 <= a <= N for a in A) and len(set(A)) == len(A)
    assert len(A) >= math.ceil(an * N / ad)
    assert best(A) == int(row['B']), row
print(f"witnesses: {len(rows)} rows OK")
row = dict(rows[-1]); row['B'] = str(int(row['B']) + 1)
A = [int(x) for x in row['witness_A'].split()]
detected = best(A) != int(row['B'])
print("negative control detected:", detected); ok &= detected
print("PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
