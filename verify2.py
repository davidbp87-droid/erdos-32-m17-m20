#!/usr/bin/env python3
"""Verifier 2 (independent, trial division, no sieve, no shared code).

Checks every witness in witness.json (original qohdoj four plus the
reviewer-found four from the EPAD qohdoj review, 27 Dec 2026): no
uncovered n in [2, bound], first_uncovered indeed uncovered.
Negative controls, asserted: mutating the largest shift (+1) must fail
to reach the bound, and the planted claim of coverage to bound+1 must
be false, for every witness.
"""
import json, sys
def is_prime(m):
    if m < 2: return False
    d = 2
    while d * d <= m:
        if m % d == 0: return False
        d += 1 if d == 2 else 2
    return True
def covered(n, A): return any(is_prime(n - a) for a in A if n - a >= 2)
data = json.load(open("witness.json")); ok = True
for w in data["witnesses"]:
    A = w["shifts"]
    assert len(A) == w["k"] and len(set(A)) == w["k"] and all(a >= 0 for a in A)
    bad = [n for n in range(2, w["M_lower_bound"] + 1) if not covered(n, A)]
    fu = w["first_uncovered"]; fu_covered = covered(fu, A)
    tag = "reviewer" if w["source"].startswith("reviewer") else "original"
    print(f"k={w['k']} [{tag}] uncovered_in_[2,{w['M_lower_bound']}]={bad[:5]} count={len(bad)} first_uncovered_covered={fu_covered}")
    ok &= (not bad and not fu_covered and fu == w["M_lower_bound"] + 1)
    B = A[:-1] + [A[-1] + 1]
    mut_bad = [n for n in range(2, w["M_lower_bound"] + 1) if not covered(n, B)]
    print(f"  mutation largest+1 uncovered count={len(mut_bad)} first={mut_bad[:1]}")
    assert mut_bad, (w["k"], tag)
    assert not covered(w["M_lower_bound"] + 1, A)
print("negative controls: largest-shift mutation and planted bound+1 claim fail for every witness: OK")
print("PASS" if ok else "FAIL"); sys.exit(0 if ok else 1)
