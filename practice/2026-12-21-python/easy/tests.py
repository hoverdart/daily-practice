import random
import unittest
from solution import first_free

def oracle(a):
    x = 1
    while x in a:
        x += 1
    return x

class Tests(unittest.TestCase):
    def test_fixed(self):
        for a, expected in [([], 1), ([4,1,2,2,-9],3), ([0,-2,8],1),
                            ([3,1,2],4), ([1,1],2), ([10**9],1)]:
            original = a[:]
            self.assertEqual(first_free(a), expected)
            self.assertEqual(a, original)

    def test_random(self):
        rng = random.Random(1221)
        for _ in range(300):
            a = [rng.randint(-5,20) for _ in range(rng.randrange(40))]
            original = a[:]
            self.assertEqual(first_free(a), oracle(a))
            self.assertEqual(a, original)

    def test_stress(self):
        a = list(range(200000,0,-1))
        self.assertEqual(first_free(a), 200001)

if __name__ == "__main__":
    unittest.main()
