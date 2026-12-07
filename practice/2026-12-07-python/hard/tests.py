import random
import unittest
from solution import mandatory_inspection


def oracle(n, edges, s, t):
    # Bellman-Ford over two layers; tuple tie-breaking after inspection.
    before = [None] * n
    after = [None] * n
    before[s] = 0
    for _ in range(2*n-1):
        nb, na = before[:], after[:]
        for i, (u, v, w, marked) in enumerate(edges):
            if marked:
                if before[u] is not None:
                    cand = (before[u] + w, i)
                    if na[v] is None or cand < na[v]:
                        na[v] = cand
            else:
                if before[u] is not None:
                    cand = before[u] + w
                    if nb[v] is None or cand < nb[v]:
                        nb[v] = cand
                if after[u] is not None:
                    cand = (after[u][0] + w, after[u][1])
                    if na[v] is None or cand < na[v]:
                        na[v] = cand
        if (nb, na) == (before, after):
            break
        before, after = nb, na
    return after[t]


class Tests(unittest.TestCase):
    def test_fixed(self):
        cases = [
            (1, [], 0, 0, None),
            (1, [(0, 0, 0, True)], 0, 0, (0, 0)),
            (2, [(0, 1, 1, False)], 0, 1, None),
            (2, [(0, 1, 2, True), (0, 1, 2, True)], 0, 1, (2, 0)),
            (3, [(0, 1, 1, True), (1, 2, 1, True)], 0, 2, None),
            (3, [(0, 1, 5, False), (1, 2, 2, True), (0, 2, 8, True)], 0, 2, (7, 1)),
            (3, [(0, 1, 1, True), (2, 1, 0, False)], 0, 2, None),
            (3, [(0, 1, 1, True), (1, 2, 0, False), (2, 0, 0, False)], 0, 0, (1, 0)),
            (3, [(0, 1, 10**12, False), (1, 2, 10**12, True)], 0, 2, (2*10**12, 1)),
            (4, [(0, 1, 1, False), (1, 2, 0, True), (2, 3, 1, False), (0, 3, 0, False)], 0, 3, (2, 1)),
        ]
        for n, edges, s, t, expected in cases:
            self.assertEqual(mandatory_inspection(n, edges, s, t), expected)

    def test_random(self):
        rng = random.Random(1209)
        for _ in range(700):
            n = rng.randint(1, 8)
            edges = [(rng.randrange(n), rng.randrange(n), rng.randrange(10), bool(rng.randrange(2)))
                     for _ in range(rng.randrange(25))]
            s, t = rng.randrange(n), rng.randrange(n)
            old = edges[:]
            self.assertEqual(mandatory_inspection(n, edges, s, t), oracle(n, edges, s, t))
            self.assertEqual(edges, old)

    def test_stress(self):
        n = 100_000
        edges = [(i, i+1, 1, i == n//2) for i in range(n-1)]
        self.assertEqual(mandatory_inspection(n, edges, 0, n-1), (n-1, n//2))


if __name__ == '__main__':
    unittest.main()
