import random
import unittest
from solution import count_bounded_segments


def oracle(a, target, lo, hi):
    answer = 0
    for i in range(len(a)):
        total = 0
        for j in range(i, min(len(a), i+hi)):
            total += a[j]
            answer += j-i+1 >= lo and total == target
    return answer


class Tests(unittest.TestCase):
    def test_fixed(self):
        cases = [([], 0, 1, 3, 0), ([0, 0, 0], 0, 1, 2, 5),
                 ([2, -2, 2], 2, 1, 3, 3), ([3, -2, 1], 1, 2, 2, 1),
                 ([1, 2], 3, 3, 5, 0), ([1, -1, 1, -1], 0, 2, 2, 3)]
        for a, target, lo, hi, expected in cases:
            self.assertEqual(count_bounded_segments(a, target, lo, hi), expected)

    def test_random(self):
        rng = random.Random(1131)
        for _ in range(1500):
            a = [rng.randrange(-5, 6) for _ in range(rng.randrange(22))]
            lo = rng.randrange(1, 25)
            hi = rng.randrange(lo, 28)
            target = rng.randrange(-12, 13)
            before = a[:]
            self.assertEqual(count_bounded_segments(a, target, lo, hi), oracle(a, target, lo, hi))
            self.assertEqual(a, before)

    def test_stress(self):
        n = 200000
        self.assertEqual(count_bounded_segments([0]*n, 0, 1, n), n*(n+1)//2)
        self.assertEqual(count_bounded_segments([1]*n, 2, 2, 2), n-1)


if __name__ == '__main__':
    unittest.main()
