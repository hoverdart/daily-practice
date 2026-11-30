import random
import unittest
from solution import shared_slots


class Tests(unittest.TestCase):
    def test_fixed(self):
        cases = [([], [], []), ([(0, 2)], [(2, 3)], []),
                 ([(0, 10)], [(1, 2), (3, 5)], [(1, 2), (3, 5)]),
                 ([(-5, 0), (0, 3)], [(-2, 3)], [(-2, 0), (0, 3)]),
                 ([(0, 4), (6, 9)], [(1, 4), (5, 8)], [(1, 4), (6, 8)])]
        for a, b, expected in cases:
            self.assertEqual(shared_slots(a, b), expected)

    def test_random(self):
        rng = random.Random(1130)
        def intervals():
            x = -10
            out = []
            for _ in range(rng.randrange(12)):
                x += rng.randrange(4)
                end = x + rng.randrange(1, 7)
                out.append((x, end))
                x = end
            return out
        for _ in range(1000):
            a, b = intervals(), intervals()
            expected = sorted((max(s, u), min(t, v)) for s, t in a for u, v in b
                              if max(s, u) < min(t, v))
            aa, bb = a[:], b[:]
            self.assertEqual(shared_slots(a, b), expected)
            self.assertEqual((a, b), (aa, bb))

    def test_stress(self):
        a = [(4*i, 4*i+3) for i in range(100000)]
        b = [(4*i+2, 4*i+4) for i in range(100000)]
        self.assertEqual(shared_slots(a, b), [(4*i+2, 4*i+3) for i in range(100000)])


if __name__ == '__main__':
    unittest.main()
