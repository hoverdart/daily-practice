import heapq
from math import inf

def activation_times(n: int, edges: list[tuple[int,int,int]],
                     seeds: list[tuple[int,int]]) -> list[int]:
    adj = [[] for _ in range(n)]
    for u,v,w in edges:
        adj[u].append((v,w))
    dist = [inf]*n
    for u,t in seeds:
        dist[u] = min(dist[u],t)
    heap = [(t,u) for u,t in enumerate(dist) if t != inf]
    heapq.heapify(heap)
    while heap:
        t,u = heapq.heappop(heap)
        if t != dist[u]:
            continue
        for v,w in adj[u]:
            candidate = t+w
            if candidate < dist[v]:
                dist[v] = candidate
                heapq.heappush(heap,(candidate,v))
    return [-1 if t == inf else t for t in dist]
