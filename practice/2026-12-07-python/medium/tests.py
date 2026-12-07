import random
import unittest
from collections import Counter
from solution import count_quota_windows


def oracle(ids, caps):
    return sum(all(c <= caps.get(x, 1) for x, c in Counter(ids[l:r]).items())
               for l in range(len(ids)) for r in range(l+1, len(ids)+1))


class Tests(unittest.TestCase):
    def test_fixed(self):
        for ids, caps, expected in [
            ([], {}, 0), ([1, 2, 1], {}, 5), ([1, 1, 1], {1: 2}, 5),
            ([1, 2, 1], {2: 0}, 2), ([7, 7], {7: 0}, 0),
            ([1, 2, 1, 2], {1: 2, 2: 1}, 8), ([0, -1, 0], {0: 3}, 6),
        ]:
            self.assertEqual(count_quota_windows(ids, caps), expected)

    def test_random(self):
        rng = random.Random(1208)
        for _ in range(900):
            ids = [rng.randrange(-2, 4) for _ in range(rng.randrange(15))]
            caps = {x: rng.randrange(4) for x in range(-3, 5) if rng.randrange(2)}
            old_ids, old_caps = ids[:], caps.copy()
            self.assertEqual(count_quota_windows(ids, caps), oracle(ids, caps))
            self.assertEqual((ids, caps), (old_ids, old_caps))

    def test_stress(self):
        n = 200_000
        self.assertEqual(count_quota_windows(list(range(n)), {}), n * (n+1) // 2)
        self.assertEqual(count_quota_windows([1] * n, {1: 0}), 0)


if __name__ == '__main__':
    unittest.main()
