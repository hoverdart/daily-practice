from collections import defaultdict


def count_bounded_segments(readings, target, lo, hi):
    prefix = [0]
    for x in readings:
        prefix.append(prefix[-1] + x)
    counts = defaultdict(int)
    answer = 0
    for end in range(1, len(prefix)):
        entering = end - lo
        leaving = end - hi - 1
        if entering >= 0:
            counts[prefix[entering]] += 1
        if leaving >= 0:
            key = prefix[leaving]
            counts[key] -= 1
            if counts[key] == 0:
                del counts[key]
        answer += counts.get(prefix[end] - target, 0)
    return answer
