"""Cross-check exact orbits with Python integers. No dependencies."""
import csv
import math
import sys
from collections import Counter
from itertools import combinations


def det(p, q):
    return p[0]*q[1] - p[1]*q[0]


def check(q, d):
    assert len(q) == 7 and (0, 0) not in q
    assert all((-x, -y) not in q for x, y in q)
    for k in (1, 3):
        for j in range(k+1):
            assert sum(x**j * y**(k-j) for x, y in q) == 0
    minors = [abs(det(p, r)) for p, r in combinations(q, 2)]
    assert max(minors) == d and math.gcd(*minors) == 1


def key(q):
    # Use the smallest nonzero minor, unlike the census. Record
    # all columns in each such frame, preserving multiplicities.
    m = min(abs(det(a, b)) for a, b in combinations(q, 2) if det(a, b))
    return (m, min(tuple(sorted((s*det(a, c), s*det(b, c)) for c in q))
                   for a in q for b in q if abs(det(a, b)) == m
                   for s in [det(a, b)//m]))


def read(path, unique):
    found = {}
    with open(path) as f:
        rows = csv.reader(f)
        if unique:
            assert next(rows)[0] == 'height'
        for row in rows:
            d, *v = map(int, row)
            assert len(v) == 14 and 1 <= d <= 100
            q = list(zip(v[::2], v[1::2]))
            check(q, d)
            k = key(q)
            if unique:
                assert k not in found
            found[k] = d
    return found


def family(t):
    return [(0,t), (1-2*t,t-1), (-1,1), (2*t-1,0),
            (2-2*t,-1), (2*t-2,1-t), (1,-t)]


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Use standard Python without -O.')
    orbits = read(sys.argv[1], True)
    other = read(sys.argv[2], False)
    assert other == orbits, (other.keys()-orbits.keys(), orbits.keys()-other.keys())
    sample = [(-3,0), (-2,-2), (-1,1), (1,2), (2,-1), (3,1), (0,-1)]
    check(sample, 6)
    assert key(sample) == key(family(2))
    for t in range(2, 101):
        d = t*(2*t-1)
        check(family(t), d)
        if d <= 100:
            assert orbits[key(family(t))] == d
    print('Both enumerations agree:', len(orbits), 'classes')
    print('Counts by height:', sorted(Counter(orbits.values()).items()))
    for h in [10, 20, 40, 60, 80, 100]:
        print(h, sum(d <= h for d in orbits.values()))
