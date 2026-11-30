import heapq


def earliest_delivery(n, links, source, target, start):
    adj = [[] for _ in range(n)]
    for u, v, period, phase, travel in links:
        adj[u].append((v, period, phase, travel))
    dist = [float('inf')] * n
    dist[source] = start
    heap = [(start, source)]
    while heap:
        t, u = heapq.heappop(heap)
        if t != dist[u]:
            continue
        if u == target:
            return t
        for v, period, phase, travel in adj[u]:
            arrival = t + (phase - t) % period + travel
            if arrival < dist[v]:
                dist[v] = arrival
                heapq.heappush(heap, (arrival, v))
    return -1
