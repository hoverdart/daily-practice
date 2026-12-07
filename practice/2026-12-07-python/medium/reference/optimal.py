def count_quota_windows(ids, caps):
    counts = {}
    left = 0
    total = 0
    for right, x in enumerate(ids):
        counts[x] = counts.get(x, 0) + 1
        while counts.get(x, 0) > caps.get(x, 1):
            y = ids[left]
            counts[y] -= 1
            if counts[y] == 0:
                del counts[y]
            left += 1
        total += right - left + 1
    return total
