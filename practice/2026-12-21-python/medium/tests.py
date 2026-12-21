import random
import unittest
from solution import quiet_span

def oracle(ids, costs, budget, k):
    best = 0
    for l in range(len(ids)):
        for r in range(l+1, len(ids)+1):
            if sum(costs[l:r]) <= budget and len(set(ids[l:r])) <= k:
                best = max(best,r-l)
    return best

class Tests(unittest.TestCase):
    def test_fixed(self):
        cases = [([],[],0,0,0), ([7,8,7,9,9],[2,1,2,3,0],5,2,3),
                 ([4,4,8],[0,0,0],0,1,2), ([1],[1],0,2,0),
                 ([1,1,2],[0,0,0],0,0,0), ([1,2,1],[1,1,1],10,1,1),
                 ([1,2,3,3],[9,1,0,0],1,2,3), ([1]*3,[10**9]*3,3*10**9,1,3)]
        for ids,costs,b,k,expected in cases:
            self.assertEqual(quiet_span(ids,costs,b,k),expected)

    def test_random(self):
        rng = random.Random(1222)
        for _ in range(500):
            n = rng.randrange(16)
            ids = [rng.randrange(-3,4) for _ in range(n)]
            costs = [rng.randrange(8) for _ in range(n)]
            b,k = rng.randrange(25),rng.randrange(n+2)
            old_ids,old_costs=ids[:],costs[:]
            self.assertEqual(quiet_span(ids,costs,b,k),oracle(ids,costs,b,k))
            self.assertEqual((ids,costs),(old_ids,old_costs))

    def test_stress(self):
        n=200000
        self.assertEqual(quiet_span([1,2]*(n//2),[1]*n,100000,2),100000)
        self.assertEqual(quiet_span(list(range(n)),[0]*n,0,10),10)

if __name__ == "__main__":
    unittest.main()
