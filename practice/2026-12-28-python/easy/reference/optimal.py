from bisect import bisect_left, bisect_right


def shelf_counts(ids, ranges):
    return [bisect_right(ids, hi) - bisect_left(ids, lo) for lo, hi in ranges]
