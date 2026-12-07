import random
import unittest
from solution import largest_clusters


def oracle(n, links):
    adj = [set() for _ in range(n)]
    out = []
    for a, b in links:
        adj[a].add(b)
        adj[b].add(a)
        seen = set()
        best = 0
        for v in range(n):
            if v in seen:
                continue
            stack = [v]
            seen.add(v)
            size = 0
            while stack:
                u = stack.pop()
                size += 1
                for w in adj[u] - seen:
                    seen.add(w)
                    stack.append(w)
            best = max(best, size)
        out.append(best)
    return out


class Tests(unittest.TestCase):
    def test_fixed(self):
        for n, links, expected in [
            (0, [], []), (5, [], []), (1, [(0, 0)], [1]),
            (5, [(0, 1), (2, 3), (1, 2), (0, 3), (3, 4)], [2, 2, 4, 4, 5]),
            (4, [(0, 1), (1, 0), (2, 2)], [2, 2, 2]),
        ]:
            self.assertEqual(largest_clusters(n, links), expected)

    def test_random(self):
        rng = random.Random(1207)
        for _ in range(600):
            n = rng.randint(1, 12)
            links = [(rng.randrange(n), rng.randrange(n)) for _ in range(rng.randrange(25))]
            old = links[:]
            self.assertEqual(largest_clusters(n, links), oracle(n, links))
            self.assertEqual(links, old)

    def test_stress(self):
        n = 100_000
        self.assertEqual(largest_clusters(n, [(i, i+1) for i in range(n-1)]), list(range(2, n+1)))


if __name__ == '__main__':
    unittest.main()
