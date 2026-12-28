from collections import deque


def count_spans(events, target, limit):
    freq = {0: 1}
    prefixes = deque([0])
    prefix = total = 0
    for delta in events:
        prefix += delta
        if len(prefixes) > limit:
            value = prefixes.popleft()
            freq[value] -= 1
            if freq[value] == 0:
                del freq[value]
        total += freq.get(prefix - target, 0)
        prefixes.append(prefix)
        freq[prefix] = freq.get(prefix, 0) + 1
    return total
