# Erdős #201, progressions of four terms: explicit N with G_4(N) < R_4(N)

R_4(N) is the size of the largest subset of {1..N} with no 4-term arithmetic progression. G_4(N) is the size of such a subset that can be guaranteed inside every set of N integers, so G_4(N) <= R_4(N).

This repository gives explicit sets which show that **G_4(N) < R_4(N) for N = 9, 10, 28, 30, 34, 54, 60 and 70.**

Partial result. It extends to four terms our earlier note on three terms, https://github.com/backlands420/erdos-201-separations.

See `RESEARCH.md` for claims, method, checks and limits.

- `sets.json`: the sets (the key is the size of the largest subset with no 4-term progression)
- `check.js`: verifies them from the definition (Node.js, no dependencies)
- `second_bb.c`, `second_sat.py`: independent checks by a separate model run
- `search_enum.c`, `search_holes.py`: the search
- `log_*.txt`: outputs

Author handle: backlands420.

Credit: the case N = 10 also follows from an earlier general construction by jartox11 (submission vq22v3, 22 December 2026). See `RESEARCH.md`.
