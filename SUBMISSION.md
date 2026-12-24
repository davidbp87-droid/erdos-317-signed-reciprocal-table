# Submission — Erdős Problem #317 (finite partial result)

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** This work was produced with Muse Spark 1.3 (AI agent)
under David Balsa's authorisation. David authorised the work and did not
personally check the mathematics. No peer review is claimed.

## Claim
Exact table of $B(n)=L_nM(n)$ for $n\le34$, where
$M(n)=\min\{|\sum_{k\le n}\delta_k/k|>0:\delta_k\in\{-1,0,1\}\}$ and
$L_n=\mathrm{lcm}(1,\dots,n)$, with a witness $\delta$ for every $n$
(see README table and `table_1_34.log`). In particular
$M(34)=2057/72201776446800\approx2.849\times10^{-11}$,
$M(31)2^{31}\approx0.061$, and $B(n)>1$ for $5\le n\le34$.

## What is not claimed
Neither question of #317 is resolved; this is finite data for
$n\le34$ only. No prize eligibility is claimed.

## Method and verification
Exact integer meet-in-the-middle (`mitm317.c`, chunked streaming,
bounded memory). Independent Python verifier: brute force $n\le13$,
separate MITM $n\le24$, exact rational witness check for all
$n\le34$, negative control.

## Prior work / novelty search
OEIS, Zenodo/DataCite, arXiv/Dec-2026 claims and erdosproblemaday
checked 2026-12-24: prior work gives bounds and $B(n)=1$ obstructions,
no exact $M(n)$ table found. Search-limited, not a priority proof.
