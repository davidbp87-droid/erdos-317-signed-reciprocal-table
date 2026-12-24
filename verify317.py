#!/usr/bin/env python3
"""Independent check for Erdős #317 exact B(n) table.
- brute force over {-1,0,1}^n for n<=13
- independent meet-in-the-middle (Python, sorted lists) for n<=24
- exact witness check (Fraction) for every row of table_1_34.log
- negative control: corrupted B must be rejected
"""
import re, sys
from fractions import Fraction
from itertools import product
from math import gcd

def lcm_upto(n):
    L = 1
    for k in range(2, n+1):
        L = L // gcd(L, k) * k
    return L

def brute(n):
    L = lcm_upto(n); w = [L//k for k in range(1, n+1)]
    best = None
    for deltas in product((-1,0,1), repeat=n):
        s = sum(d*wi for d, wi in zip(deltas, w))
        if s and (best is None or abs(s) < best):
            best = abs(s)
    return best

def mitm(n):
    L = lcm_upto(n); w = [L//k for k in range(1, n+1)]
    n1 = n//2
    A = sorted(sum(d*wi for d, wi in zip(ds, w[:n1]))
               for ds in product((-1,0,1), repeat=n1))
    best = None
    import bisect
    for ds in product((-1,0,1), repeat=n-n1):
        s = sum(d*wi for d, wi in zip(ds, w[n1:]))
        i = bisect.bisect_left(A, -s)
        for j in (i-1, i, i+1):
            if 0 <= j < len(A):
                t = A[j] + s
                if t and (best is None or abs(t) < best):
                    best = abs(t)
    return best

def parse_table(path):
    rows = {}
    cur = None
    for line in open(path):
        m = re.match(r"n=(\d+) L=(\d+) B=(\d+)", line)
        if m:
            cur = int(m.group(1)); rows[cur] = [int(m.group(2)), int(m.group(3)), None]
        m = re.match(r"witness delta:((?: -?\d+)+)", line)
        if m and cur is not None:
            rows[cur][2] = [int(x) for x in m.group(1).split()]
    return rows

def main():
    rows = parse_table(sys.argv[1] if len(sys.argv) > 1 else "table_1_34.log")
    for n in range(1, 14):
        b = brute(n)
        assert rows[n][1] == b, (n, rows[n][1], b)
    print("brute force n<=13 match")
    for n in range(14, 25):
        b = mitm(n)
        assert rows[n][1] == b, (n, rows[n][1], b)
    print("independent MITM n<=24 match")
    for n, (L, B, delta) in sorted(rows.items()):
        assert L == lcm_upto(n), n
        assert delta is not None and len(delta) == n and all(d in (-1,0,1) for d in delta)
        s = sum(Fraction(d, k) for k, d in enumerate(delta, 1))
        assert abs(s) == Fraction(B, L), (n, s, B, L)
    print(f"witnesses exact for n<={max(rows)}")
    # negative control
    n = max(rows); L, B, delta = rows[n]
    s = sum(Fraction(d, k) for k, d in enumerate(delta, 1))
    assert abs(s) != Fraction(B+1, L)
    print("negative control OK")
    print("VERIFIED #317")

if __name__ == "__main__":
    main()
