from random import Random
from solution import shelf_counts


def main():
    count = 0
    def check(ids, ranges, expected):
        nonlocal count
        original = ids[:], ranges[:]
        assert shelf_counts(ids, ranges) == expected, (ids[:20], ranges[:20])
        assert (ids, ranges) == original, 'Input mutated'
        count += 1
    check([], [(0, 0)], [0])
    check([1, 2, 2, 5], [(2, 2), (0, 3), (6, 9)], [2, 3, 0])
    check([-5, -5, 0, 9], [(-5, 9), (-4, -1)], [4, 0])
    check([7], [], [])
    check([3, 3, 3], [(3, 3), (2, 2), (4, 4)], [3, 0, 0])
    rng = Random(61)
    for _ in range(300):
        ids = sorted(rng.randint(-10, 10) for _ in range(rng.randrange(30)))
        ranges = [tuple(sorted((rng.randint(-15, 15), rng.randint(-15, 15)))) for _ in range(rng.randrange(15))]
        check(ids, ranges, [sum(lo <= x <= hi for x in ids) for lo, hi in ranges])
    check([4] * 200_000, [(4, 4)] * 100_000, [200_000] * 100_000)
    print(f'{count} cases passed')


if __name__ == '__main__':
    main()
