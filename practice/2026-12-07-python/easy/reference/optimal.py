def largest_clusters(n, links):
    parent = list(range(n))
    size = [1] * n
    best = 1 if n else 0
    result = []

    def find(x):
        while x != parent[x]:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    for a, b in links:
        a, b = find(a), find(b)
        if a != b:
            if size[a] < size[b]:
                a, b = b, a
            parent[b] = a
            size[a] += size[b]
            best = max(best, size[a])
        result.append(best)
    return result
