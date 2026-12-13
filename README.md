# Seven chiral Weyl fermions under U(1) × U(1)

[中文说明](RESULTS.zh.md) · [Charge table](census.csv) · [Enumeration proof](METHOD.md)

**57 inequivalent primitive spectra have height at most 100. The smallest height is 6, with exactly one class.** There are infinitely many inequivalent spectra without a height bound. Below is one explicit family. The finite census does not claim to parametrize every solution at arbitrary height.

| Maximum height | 10 | 20 | 30 | 40 | 50 | 60 | 70 | 80 | 90 | 100 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Classes | 1 | 5 | 8 | 15 | 21 | 26 | 33 | 41 | 49 | 57 |

## Precise scope

Each column $q_i=(x_i,y_i)^T$ is the integer charge of one left-handed Weyl fermion in four dimensions. We impose the two mixed gravitational and four cubic local anomaly equations

$$
\sum_i x_i=\sum_i y_i=\sum_i x_i^3=\sum_i x_i^2y_i=\sum_i x_i y_i^2=\sum_i y_i^3=0.
$$

All seven columns are nonzero. No two sum to zero. Repetitions are allowed. The matrix has rank two and the gcd of its 21 minors is one, so the columns generate the full charge lattice. Equivalence allows all integral basis changes in $GL(2,\mathbb Z)$ and all particle permutations. The invariant height is

$$
H=\max_{i<j}|\det(q_i,q_j)|.
$$

Each row of [census.csv](census.csv) is one representative, in alternating x,y order. The height bound applies to determinants. Individual charges depend on the chosen basis.

## An infinite family

For each integer $t\ge 2$, take

$$
Q(t)=\begin{pmatrix}
0&1-2t&-1&2t-1&2-2t&2t-2&1\\
t&t-1&1&0&-1&1-t&-t
\end{pmatrix}.
$$

The pure anomalies vanish by opposite pairing within each row. For the mixed terms, collect equal squared factors. This gives

$$
\sum x_i^2 y_i=(2t-1)^2(t-1)+1-4t(t-1)^2-t=0,
$$

$$
\sum x_i y_i^2=-(t-1)^2-1+(2-2t)+t^2=0.
$$

The minors have absolute values in the following set, as obtained by expanding the 21 determinants.

$$
\{t,\ t-1,\ 2t-1,\ t(2t-1),\ 2t(t-1),\ (t-1)(2t-1),\ 2t^2-2t+1\}.
$$

All are positive. The first and third columns give minor $t$ and the second and sixth give $t-1$, proving primitivity. The maximum $t(2t-1)$ increases strictly, proving inequivalence. At $t=2$ the height is 6. At height 18 the census already has two classes outside this family.

## Reproduce

Use GNU Make, a C++17 compiler and Python 3.9+ with no external libraries.

```sh
make check
```

This regenerates the table byte for byte with a determinant-chart search, repeats the search in integer Hermite coordinates, and compares exact orbit keys with Python. It also checks the family for 99 parameters and identifies the example below with $Q(2)$.

```text
X   -3  -2  -1   1   2   3   0
Y    0  -2   1   2  -1   1  -1
```

For a quick census at a smaller height use `make build/census && build/census 20`. Both executables accept bounds 1 through 100. The default is 20.

## Context

B. Gripaios and K. Le Nguyen Nguyen, [Anomaly cancellation for two U(1) factors](https://arxiv.org/abs/2607.09879), §5, equation (5.1) and the discussion on pp. 25–26 (v1, 2026), discuss the seven-fermion case after studying six fermions. The requirement of no neutral column here excludes extending a six-fermion spectrum by a spectator. The rank, lattice and chirality assumptions above fix exactly what is counted.

This is a computational research note with reproducible code. No claim of publication priority or peer review is made.
