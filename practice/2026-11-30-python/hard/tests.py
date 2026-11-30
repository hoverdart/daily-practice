import random
import unittest
from solution import earliest_delivery


def oracle(n, links, source, target, start):
    # Explicit time-expanded reachability, including a wait edge at each tick.
    step = max((p-1+w for _, _, p, _, w in links), default=1)
    horizon = start + (n-1)*step
    reached = [set() for _ in range(horizon-start+1)]
    reached[0].add(source)
    for t in range(start, horizon+1):
        here = reached[t-start]
        if target in here:
            return t
        if t < horizon:
            reached[t-start+1].update(here)
        for u, v, p, phase, w in links:
            if u in here and t % p == phase and t+w <= horizon:
                reached[t+w-start].add(v)
    return -1


class Tests(unittest.TestCase):
    def test_fixed(self):
        cases = [(1, [], 0, 0, 12, 12), (2, [], 0, 1, 0, -1),
                 (2, [(0, 1, 5, 2, 3)], 0, 1, 2, 5),
                 (2, [(0, 1, 5, 2, 3)], 0, 1, 3, 10),
                 (3, [(0, 2, 10, 9, 1), (0, 1, 1, 0, 2), (1, 2, 3, 0, 1)], 0, 2, 0, 4),
                 (3, [(0, 1, 1, 0, 10), (0, 1, 1, 0, 1), (1, 2, 2, 0, 1)], 0, 2, 0, 3),
                 (2, [(0, 1, 10**9, 0, 1)], 0, 1, 10**12+1, 10**12+10**9+1)]
        for n, links, s, t, start, expected in cases:
            self.assertEqual(earliest_delivery(n, links, s, t, start), expected)

    def test_random(self):
        rng = random.Random(1132)
        for _ in range(1500):
            n = rng.randrange(1, 8)
            links = []
            for _ in range(rng.randrange(25)):
                p = rng.randrange(1, 7)
                links.append((rng.randrange(n), rng.randrange(n), p, rng.randrange(p), rng.randrange(1, 6)))
            s, t, start = rng.randrange(n), rng.randrange(n), rng.randrange(12)
            before = links[:]
            self.assertEqual(earliest_delivery(n, links, s, t, start), oracle(n, links, s, t, start))
            self.assertEqual(links, before)

    def test_stress(self):
        n = 100000
        links = [(i, i+1, 3, 0, 1) for i in range(n-1)]
        self.assertEqual(earliest_delivery(n, links, 0, n-1, 0), 3*(n-2)+1)


if __name__ == '__main__':
    unittest.main()
