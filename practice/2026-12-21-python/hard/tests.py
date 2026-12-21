import random
import unittest
from solution import activation_times

def oracle(n,edges,seeds):
    # Synchronous Bellman-Ford: each pass allows one more network edge.
    d=[float("inf")]*n
    for u,t in seeds:
        d[u]=min(d[u],t)
    for _ in range(max(0,n-1)):
        nxt=d[:]
        for u,v,w in edges:
            nxt[v]=min(nxt[v],d[u]+w)
        d=nxt
    return [-1 if x==float("inf") else x for x in d]

class Tests(unittest.TestCase):
    def test_fixed(self):
        cases=[(0,[],[],[]),(3,[],[],[-1]*3),
               (5,[(0,1,4),(2,1,1),(1,3,2),(3,2,0)],[(0,0),(2,2)],[0,3,2,5,-1]),
               (2,[(0,1,1)],[(0,0),(1,9)],[0,1]),
               (2,[(0,1,9),(0,1,0),(1,0,0)],[(0,8),(0,2)],[2,2]),
               (3,[(0,1,10**9),(1,2,10**9)],[(0,10**9)],[10**9,2*10**9,3*10**9]),
               (2,[(0,0,0),(0,1,5)],[(1,0)],[-1,0])]
        for n,e,s,expected in cases:
            self.assertEqual(activation_times(n,e,s),expected)

    def test_random(self):
        rng=random.Random(1223)
        for _ in range(400):
            n=rng.randrange(1,10)
            e=[(rng.randrange(n),rng.randrange(n),rng.randrange(10)) for _ in range(rng.randrange(40))]
            s=[(rng.randrange(n),rng.randrange(20)) for _ in range(rng.randrange(12))]
            old=e[:],s[:]
            self.assertEqual(activation_times(n,e,s),oracle(n,e,s))
            self.assertEqual((e,s),old)

    def test_stress(self):
        n=100000
        self.assertEqual(activation_times(n,[(i,i+1,1) for i in range(n-1)],[(0,5)]),list(range(5,n+5)))

if __name__ == "__main__":
    unittest.main()
