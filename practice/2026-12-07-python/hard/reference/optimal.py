from heapq import heappush, heappop


def mandatory_inspection(n, edges, s, t):
    forward = [[] for _ in range(n)]
    reverse = [[] for _ in range(n)]
    for u, v, w, marked in edges:
        if not marked:
            forward[u].append((v, w))
            reverse[v].append((u, w))

    def distances(graph, start):
        dist = [float('inf')] * n
        dist[start] = 0
        heap = [(0, start)]
        while heap:
            d, u = heappop(heap)
            if d != dist[u]:
                continue
            for v, w in graph[u]:
                nd = d + w
                if nd < dist[v]:
                    dist[v] = nd
                    heappush(heap, (nd, v))
        return dist

    before = distances(forward, s)
    after = distances(reverse, t)
    best = None
    for i, (u, v, w, marked) in enumerate(edges):
        if marked and before[u] != float('inf') and after[v] != float('inf'):
            candidate = (before[u] + w + after[v], i)
            if best is None or candidate < best:
                best = candidate
    return best
