from random import Random
from solution import count_spans


def brute(a, target, limit):
    count = 0
    for i in range(len(a)):
        s = 0
        for j in range(i, min(len(a), i + limit)):
            s += a[j]
            count += s == target
    return count


def main():
    count = 0
    def check(a, t, k, expected):
        nonlocal count
        original = a[:]
        assert count_spans(a, t, k) == expected, (a[:20], t, k, expected)
        assert a == original
        count += 1
    check([], 0, 0, 0)
    check([0, 0, 0], 0, 2, 5)
    check([3, -2, 3], 1, 2, 2)
    check([1, -1, 1], 0, 1, 0)
    check([1, -1, 1], 0, 3, 2)
    check([5, -5], 0, 0, 0)
    check([-2, -2, 1], -2, 3, 2)
    rng = Random(62)
    for _ in range(500):
        a = [rng.randint(-4, 4) for _ in range(rng.randrange(22))]
        t, k = rng.randint(-8, 8), rng.randrange(len(a) + 1)
        check(a, t, k, brute(a, t, k))
    n, k = 200_000, 1000
    check([0] * n, 0, k, k * (k + 1) // 2 + (n - k) * k)
    check([0] * n, 0, n, n * (n + 1) // 2)
    print(f'{count} cases passed')


if __name__ == '__main__':
    main()
