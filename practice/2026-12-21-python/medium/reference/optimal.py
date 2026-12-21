def quiet_span(ids: list[int], costs: list[int], budget: int, k: int) -> int:
    counts = {}
    left = total = best = 0
    for right, x in enumerate(ids):
        counts[x] = counts.get(x, 0) + 1
        total += costs[right]
        while total > budget or len(counts) > k:
            y = ids[left]
            total -= costs[left]
            counts[y] -= 1
            if counts[y] == 0:
                del counts[y]
            left += 1
        best = max(best, right - left + 1)
    return best
