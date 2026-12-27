# Erdős Problem #32 — finite partial: M(17)≥1338, M(18)≥1390, M(19)≥1633, M(20)≥1838

**PARTIAL result only. Erdős #32 remains open. This is not a complete
solution and is not prize-eligible** (the $50 prize concerns whether an
additive complement to the primes with O(log N) elements exists; nothing
asymptotic is claimed here).

## Claim

Let M(k) be the largest N such that some set A of k non-negative shifts has
every integer n in [2, N] equal to p + a for a prime p and a in A.
Explicit witnesses (`witness.json`) give:

| k | shifts | first uncovered | bound |
|---|---|---|---|
| 17 | 0,1,2,3,4,5,58,72,74,76,77,78,109,131,217,219,1203 | 1339 | M(17) ≥ 1338 |
| 18 | 0,1,2,3,4,5,58,74,76,77,78,98,109,217,221,252,255,567 | 1391 | M(18) ≥ 1390 |
| 19 | 0,1,2,3,4,5,18,36,77,100,109,132,196,217,221,255,332,524,567 | 1634 | M(19) ≥ 1633 |
| 20 | 0,1,2,3,4,5,18,36,77,100,109,132,196,217,219,221,332,524,1005,1555 | 1839 | M(20) ≥ 1838 |

No exact value of M(k) is claimed for k ≥ 16; each M(k) may be larger.
In particular no exact f(N) range beyond the previously known one is
claimed, since M(16) is not known exactly (only M(16) ≥ 1243, see below).

## Prior work and novelty check (27 Dec 2026)

- EPAD submission xjtd39 (VERIFIED 23 Dec 2026): M(1..15) = 3, 8, 14, 26,
  39, 94, 118, 149, 179, 302, 395, 534, 591, 802, 958, and f(N) = 16 for
  959 ≤ N ≤ 1210. That review found no table of these values in OEIS or
  DataCite.
- David Balsa, 27 Dec 2026 (erdos-32-m16-1243): M(16) ≥ 1243. The present
  package is strictly stronger in scope: new lower bounds for k = 17..20.
  Attempts this session to improve M(16) beyond 1243 (exhaustive 1-swap
  hill-climbing: the 1243 witness is 1-swap locally optimal; iterated
  local search, 40 perturbations) found no 16-shift cover past 1243;
  that proves nothing about M(16).
- EPAD r5qbv2 / zctrz9 (VERIFIED Dec 2026) concern the different
  capped-offset quantity F(N), not M(k).
- Searches on 27 Dec 2026 of OEIS (including b-file/Links terms), Zenodo,
  DataCite and EPAD December 2026 claims located no M(17), M(18), M(19)
  or M(20) value. This is a dated negative search, not a priority proof.
  If larger covers are already known, this package is a rediscovery and
  the claim should be downgraded accordingly.
- Asymptotic context (not touched): Radomskii arXiv:2610.14127 reportedly
  answers the O(log N) variant negatively; not checked here.

## How it was found

Greedy best-addition plus exhaustive 1-swap hill-climbing
(`search_hill.c`, objective: first uncovered n, tie-break weighted
uncovered count, weights exp(-(n-2)/300)) starting from the M(16) ≥ 1243
witness, then iterated local search (`search_ils.c`: random 1–3 shift
perturbations + hill-climbing, weights exp(-(n-2)/scale), scale
150–300, run with `nice -n 10`). Chain: best single addition 1203 gave
k=17 first-uncovered 1339 (ILS 100 perturbations, no improvement);
k=18 reached 1391 via ILS; k=19 reached 1634 via ILS; k=20 reached
1839 via best-addition 1593 + ILS. Heuristic failure to go further
proves nothing about optimality.

## Verification

- `python3 verify.py` — sieve-based check: each witness has k distinct
  non-negative shifts, first uncovered exactly as claimed; drop-one
  negative controls (dropping any shift drops first-uncovered to
  ≤1244 / ≤781 / ≤1269 / ≤1634 respectively).
- `python3 verify2.py` — independent second implementation (trial
  division, no sieve, no shared code): no uncovered n in [2, bound],
  first-uncovered indeed uncovered, and mutated-witness negative
  controls (largest shift +1 fails in every case).
- Clean-copy test: both verifiers run from a fresh copy of this
  directory; output in `clean_copy.log`.
- `SHA256SUMS` lists file hashes.

## Authorship and disclosure

Author: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
AI disclosure: this package was produced by Muse Spark 1.3 (an AI system,
Meta) working for David Balsa. David authorised publication but did not
personally check the mathematics. There has been no human peer review.
