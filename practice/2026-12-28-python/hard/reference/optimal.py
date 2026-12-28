from heapq import heappop, heappush


def return_times(n, edges, closing, source):
    if closing[source] == 0:
        return [-1] * n
    adj = [[] for _ in range(n)]
    for u, v, w in edges:
        adj[u].append((v, w))
    dist = [float('inf')] * n
    dist[source] = 0
    heap = [(0, source)]
    while heap:
        t, u = heappop(heap)
        if t != dist[u]:
            continue
        for v, w in adj[u]:
            arrival = t + w
            if arrival < closing[v] and arrival < dist[v]:
                dist[v] = arrival
                heappush(heap, (arrival, v))
    return [-1 if t == float('inf') else t for t in dist]
