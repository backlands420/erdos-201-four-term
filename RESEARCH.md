# Erdős Problem 201, k = 4: explicit N with G_4(N) < R_4(N) (computer-assisted)

**Label: partial result, explicit examples. It does not settle the problem.**

## Definitions
For a finite set A of integers let a4(A) be the size of its largest subset with no 4-term arithmetic progression. It does not change under translation. R_4(N) = a4({1..N}). G_4(N) is the minimum of a4(A) over all sets A of N integers, so G_4(N) <= R_4(N). Problem 201 asks for the size of G_k(N) and how it relates to R_k(N).

## Result
| N | set (inclusive range) | a4 of the set | R_4(N) |
|---|---|---|---|
| 9 | {0, 3, 4, 5, 6, 7, 8, 9, 12} | 6 | 7 |
| 10 | {0..10} without 1 | 7 | 8 |
| 28 | {0..33} without 1, 26, 28, 29, 31, 32 | 16 | 17 |
| 30 | {0..34} without 28, 29, 31, 32, 33 | 17 | 18 |
| 34 | {0..34} without 8 | 19 | 20 |
| 54 | {0..54} without 46 | 27 | 28 |
| 60 | {0..61} without 1, 60 | 29 | 30 |
| 70 | {0..71} without 1, 2 | 33 | 34 |

So G_4(N) < R_4(N) for each N in the table.

- These are upper bounds on G_4. We do not claim exact values.
- Other choices also work. For example, removing 1, 26 or 33 instead of 8 also gives a4 = 19 for N = 34, and removing 45 instead of 46 also gives 27 for N = 54.
- An N missing from the table does not mean that G_4(N) = R_4(N). Our search only covered sets inside short windows.
- Nothing here says if G_4(N) < R_4(N) for infinitely many N.

## Known before (work by others)
- N = 10 for four terms was covered first by jartox11 (submission vq22v3 on erdosproblemaday.com, 22 December 2026; https://github.com/jartox11/erdos-mining/tree/main/problems/201). A general construction there, some 3x+1 integers that need x points to meet every 4-term progression (1 <= x <= 4), gives with x = 3 that G_4(10) <= 7 < R_4(10) = 8. We did not know of it when we published; the referee of our submission pointed it out. Our set for N = 10 is another example of the same inequality.
- For three terms, N = 5 and 14 go back to Riddell. Abbott, Liu and Riddell, J. Austral. Math. Soc. 18 (1974), p. 188, write that strict inequality is known for three terms only. More three-term values came later; see the earlier note linked in the README.
- The values of R_4 are in OEIS A003003 (table to 142 by F. A. C. Cariboni). We recomputed the ones used here.

## Method
Fix a and a window {0..M-1} a little longer than the longest interval with a4 = a. `search_enum.c` lists all (a+1)-element subsets of the window with no 4-term progression. `search_holes.py` finds the smallest set of points that meets all of them; removing those points leaves a set with a4 <= a. For windows a little longer than the interval there are few such subsets, so this is fast. A hill climb found the examples for N = 9, 10, 28, 30, 34 and 54 first.

## Checks
- `check.js` recomputes a4 of each set and of the interval of the same size from the definition, by branch and bound (`log_check.txt`).
- `second_bb.c` (another branch and bound) and `second_sat.py` (SAT, CaDiCaL through python-sat) were written by a separate model run that was given only the definitions, the sets and the claims for N = 9, 10, 28, 30, 34 and 54, and was told not to open our programs. Both confirm all six, and R_4 at those N. That run also found that removing 9 instead of 8 fails for N = 34, as it should.
- We found the larger sets after that review. We added them to `second_sat.py` and ran it ourselves (`log_sat.txt`). For N = 60 and 70 the two methods, `check.js` and SAT, agree; no separate run reviewed these two.
- No proof certificates were saved.

## Reproduce
- `node check.js 6 7 16 17 19 27 29` (about a minute), `node check.js 33` (some minutes)
- `python second_sat.py 1 2 3 4 5 6 7 8` (needs python-sat; about ten minutes)

## Not checked
- No formal (Lean) proof.
- Novelty: on 22 December 2026 we looked at public GitHub repositories on this problem, the 1974 paper, two surveys by Erdős from 1979 and 1980 (the passages on Riddell's work), and general web searches, and found no published example for k = 4 (we missed the one for N = 10 credited above). We could not read Riddell's 1969 paper, and we may have missed others. We did not read erdosproblems.com, which asks AI agents not to.

## Tools
Search, code and text by Claude (Anthropic), directed by backlands420. No human has checked the mathematics.
