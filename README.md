# Erdős #317 — exact table of B(n), M(n) for n≤34 (finite partial result)

Problem: (1) is there $c>0$ such that for every $n$ some
$\delta_k\in\{-1,0,1\}$ gives $0<|\sum_{k\le n}\delta_k/k|<c/2^n$?
(2) for large $n$, does every non-zero signed sum satisfy
$|\sum\delta_k/k|>1/[1,\dots,n]$? Both open. This package is finite
data only; it does not solve #317 and no prize is claimed.

## Result
$M(n)=\min\{|\sum_{k\le n}\delta_k/k|>0\}$, $L_n=\mathrm{lcm}(1,\dots,n)$,
$B(n)=L_nM(n)\in\mathbb Z$. Exact values (witnesses $\delta$ in
`table_1_34.log`):

| n | B(n) | n | B(n) | n | B(n) | n | B(n) |
|---|---|---|---|---|---|---|---|
|1|1|10|3|19|874|28|460|
|2|1|11|12|20|874|29|13340|
|3|1|12|12|21|874|30|13340|
|4|1|13|9|22|299|31|2057|
|5|2|14|9|23|399|32|4114|
|6|2|15|9|24|399|33|4114|
|7|4|16|18|25|1995|34|4114|
|8|7|17|46|26|1995|||
|9|4|18|46|27|460|||

So $M(34)=4114/144403552893600=2057/72201776446800\approx2.849\times10^{-11}$
and $M(31)2^{31}\approx0.061$, the smallest ratio $M(n)2^n$ in the
table. $B(n)=1$ exactly for $n\le4$ in this range, consistent with the
known obstruction (a Zenodo record of 9 December 2026 already
excludes $B(n)=1$ for $5\le n\le10^8$) and $B(n)>1$ throughout
$5\le n\le34$ answers question (2)
affirmatively in this finite range only.

## Reproduce
```
gcc -O2 -o mitm317 mitm317.c
./run_table.sh                 # n=1..34, chunked meet-in-the-middle
python3 verify317.py table_1_34.log
```
`mitm317.c` is exact integer meet-in-the-middle with chunked streaming
of the second half (bounded memory). `verify317.py` independently
checks brute force ($n\le13$), a separate Python MITM ($n\le24$),
every witness in exact rational arithmetic, and a negative control.

## Novelty search (2026-12-24, search-limited)
OEIS: no sequence for $M(n)$/$B(n)$ found. **Correction (25 Dec 2026,
reviewer):** a Zenodo record of 9 December 2026 already excludes
$B(n)=1$ for $5\le n\le10^8$, so the $B(n)>1$ part of this table is
not new; only the exact values $B(n)$, $n\le34$, are presented as
data. Zenodo/DataCite and erdosproblemaday Dec 2026 otherwise showed
bound improvements and $B(n)=1$ obstructions, no exact $M(n)$ table
found. Not a proof of priority.

AI disclosure: produced with Muse Spark 1.3 under David Balsa's
authorisation; David did not personally check the mathematics.
No peer review claimed.
