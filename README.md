# Erdős Problem #32 — finite partial: M(17)≥1390, M(18)≥1813, M(19)≥1926, M(20)≥2600 (reviewer-found witnesses)

**PARTIAL result only. Erdős #32 remains open. This is not a complete
solution and is not prize-eligible** (the $50 prize concerns whether an
additive complement to the primes with O(log N) elements exists; nothing
asymptotic is claimed here).

EPAD verdict (27 Dec 2026, submission qohdoj,
https://erdosproblemaday.com/submission/qohdoj): **VERIFIED** for the
four original bounds M(17) ≥ 1338, M(18) ≥ 1390, M(19) ≥ 1633,
M(20) ≥ 1838 — but the reviewer found much stronger covers in a few
minutes and listed the shift sets in the review. This correction
(27 Dec 2026) cites those reviewer-found witnesses as the reviewer's,
not ours, re-verifies them adversarially, and withdraws any suggestion
that the original bounds are strong or best-known: they are superseded
in strength by the reviewer's sets below.

## Claim

Let M(k) be the largest N such that some set A of k non-negative shifts has
every integer n in [2, N] equal to p + a for a prime p and a in A.
Explicit witnesses (`witness.json`) give:

Reviewer-found witnesses (EPAD qohdoj review, 27 Dec 2026; weighted
local search from random starts, per the review — **found by the
reviewer, not by us**; independently re-verified here, see Verification):

| k | shifts (reviewer's) | first uncovered | bound |
|---|---|---|---|
| 17 | 0,2,3,4,5,27,43,48,50,52,59,181,219,348,436,529,581 | 1391 | M(17) ≥ 1390 |
| 18 | 0,1,2,5,9,14,18,21,23,40,45,92,94,108,109,257,316,337 | 1814 | M(18) ≥ 1813 |
| 19 | 0,2,3,4,7,16,19,21,23,32,57,65,110,185,216,324,401,538,733 | 1927 | M(19) ≥ 1926 |
| 20 | 0,1,4,5,14,15,16,17,32,33,94,95,96,97,108,109,176,177,580,581 | 2601 | M(20) ≥ 2600 |

Original witnesses of this package (qohdoj submission, VERIFIED
27 Dec 2026; kept for the record, **superseded in strength** by the
reviewer's sets above — e.g. the original M(18) ≥ 1390 equals the
reviewer's M(17) bound):

| k | shifts (original) | first uncovered | bound |
|---|---|---|---|
| 17 | 0,1,2,3,4,5,58,72,74,76,77,78,109,131,217,219,1203 | 1339 | M(17) ≥ 1338 |
| 18 | 0,1,2,3,4,5,58,74,76,77,78,98,109,217,221,252,255,567 | 1391 | M(18) ≥ 1390 |
| 19 | 0,1,2,3,4,5,18,36,77,100,109,132,196,217,221,255,332,524,567 | 1634 | M(19) ≥ 1633 |
| 20 | 0,1,2,3,4,5,18,36,77,100,109,132,196,217,219,221,332,524,1005,1555 | 1839 | M(20) ≥ 1838 |

No exact value of M(k) is claimed for k ≥ 16; each M(k) may be larger
(the reviewer likewise noted their sets are not optimal as far as they
know). In particular no exact f(N) range beyond the previously known
one is claimed, since M(16) is not known exactly (only M(16) ≥ 1243,
see below).

## Prior work and novelty check (27 Dec 2026, updated after qohdoj)

- EPAD submission xjtd39 (VERIFIED 23 Dec 2026): M(1..15) = 3, 8, 14, 26,
  39, 94, 118, 149, 179, 302, 395, 534, 591, 802, 958, and f(N) = 16 for
  959 ≤ N ≤ 1210. That review found no table of these values in OEIS or
  DataCite.
- David Balsa, 27 Dec 2026 (erdos-32-m16-1243, EPAD kl3z3h VERIFIED):
  M(16) ≥ 1243. Attempts that session to improve M(16) beyond 1243
  (exhaustive 1-swap hill-climbing: the 1243 witness is 1-swap locally
  optimal; iterated local search, 40 perturbations) found no 16-shift
  cover past 1243; that proves nothing about M(16).
- EPAD r5qbv2 / zctrz9 (VERIFIED Dec 2026) concern the different
  capped-offset quantity F(N), not M(k).
- Searches on 27 Dec 2026 of OEIS (including b-file/Links terms), Zenodo,
  DataCite and EPAD December 2026 claims located no M(17), M(18), M(19)
  or M(20) value at the time of the original submission. That dated
  negative search is **no longer a novelty or strength claim**: the
  qohdoj reviewer the same day produced the stronger bounds above, so
  the original bounds are not the best known to us and are not presented
  as such anywhere in this package. The reviewer bounds themselves are
  cited to the review, not claimed as ours.
- Asymptotic context (not touched): Radomskii arXiv:2610.14127 reportedly
  answers the O(log N) variant negatively; not checked here.

## How it was found

Original witnesses: greedy best-addition plus exhaustive 1-swap
hill-climbing (`search_hill.c`, objective: first uncovered n, tie-break
weighted uncovered count, weights exp(-(n-2)/300)) starting from the
M(16) ≥ 1243 witness, then iterated local search (`search_ils.c`: random
1–3 shift perturbations + hill-climbing, weights exp(-(n-2)/scale), scale
150–300, run with `nice -n 10`). Chain: best single addition 1203 gave
k=17 first-uncovered 1339 (ILS 100 perturbations, no improvement);
k=18 reached 1391 via ILS; k=19 reached 1634 via ILS; k=20 reached
1839 via best-addition 1593 + ILS. As the reviewer pointed out, extending
the previous witness was the weak strategy; heuristic failure to go
further proves nothing about optimality.

Reviewer witnesses: found by the EPAD reviewer in a few minutes by
weighted local search from random starts (their description in the qohdoj
review), checked by them by sieve and by trial division, and re-verified
here by both verifiers in this package.

Brief random-restart attempt in this correction (27 Dec 2026, `nice
-n 10`, following the reviewer's suggestion; no improvement claimed):
simulated annealing from random sets (1M iterations each) reached only
M(17) ≥ 1010 (2 restarts, scale 350) and M(20) ≥ 1359 (1 restart, scale
500); iterated local search from a spread random-style start (scale 700,
8 perturbations) reached M(20) ≥ 1707. All well below the reviewer's
bounds, so nothing from this attempt is claimed; it is recorded only to
show the suggested restart strategy was tried briefly and did not
surpass the reviewer sets in the time spent.

## Verification

Both verifiers check all eight witnesses in `witness.json` (original
four and reviewer four, each labelled by source):

- `python3 verify.py` — sieve-based check: each witness has k distinct
  non-negative shifts, first uncovered exactly as claimed; asserted
  negative control: dropping any single shift drops first-uncovered to
  at most the claimed bound, for every witness.
- `python3 verify2.py` — independent second implementation (trial
  division, no sieve, no shared code): no uncovered n in [2, bound],
  first-uncovered indeed uncovered; asserted negative controls:
  mutating the largest shift (+1) fails to reach the bound, and the
  planted claim of coverage to bound+1 is false, for every witness.
- Clean-copy test: both verifiers run from a fresh copy of this
  directory; output in `clean_copy.log`.
- `SHA256SUMS` lists file hashes.

## Authorship and disclosure

Author: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: this package was produced by Muse Spark 1.3 (an AI system,
Meta) working for David Balsa. David authorised publication but did not
personally check the mathematics. There has been no human peer review.
The four stronger witnesses above are the EPAD reviewer's, cited as such.
