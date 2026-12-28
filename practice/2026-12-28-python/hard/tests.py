from random import Random
from solution import return_times


def brute(n, edges, closing, source):
    d = [float('inf')] * n
    if closing[source] > 0:
        d[source] = 0
    for _ in range(n - 1):
        next_d = d[:]
        for u, v, w in edges:
            t = d[u] + w
            if t < closing[v]:
                next_d[v] = min(next_d[v], t)
        d = next_d
    return [-1 if t == float('inf') else t for t in d]


def main():
    count = 0
    def check(n, e, c, s, expected):
        nonlocal count
        original = e[:], c[:]
        assert return_times(n, e, c, s) == expected, (n, e[:20], c[:20], s)
        assert (e, c) == original
        count += 1
    check(1, [], [1], 0, [0])
    check(1, [], [0], 0, [-1])
    check(3, [(0, 1, 4), (1, 2, 1)], [1, 4, 10], 0, [0, -1, -1])
    check(4, [(0, 1, 7), (0, 2, 2), (2, 1, 1), (1, 3, 2)], [1, 9, 9, 6], 0, [0, 3, 2, 5])
    check(3, [(0, 1, 0), (1, 0, 0), (1, 2, 1), (0, 1, 2)], [1, 1, 2], 0, [0, 0, 1])
    check(3, [(2, 1, 1)], [9, 9, 9], 2, [-1, 1, 0])
    rng = Random(63)
    for _ in range(400):
        n = rng.randrange(1, 10)
        e = [(rng.randrange(n), rng.randrange(n), rng.randrange(9)) for _ in range(rng.randrange(40))]
        c = [rng.randrange(25) for _ in range(n)]
        s = rng.randrange(n)
        check(n, e, c, s, brute(n, e, c, s))
    n = 100_000
    check(n, [(i, i + 1, 1) for i in range(n - 1)], [n] * n, 0, list(range(n)))
    print(f'{count} cases passed')


if __name__ == '__main__':
    main()
