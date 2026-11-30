# Earliest Delivery on a Scheduled Network

A directed delivery network has n vertices numbered 0 through n-1. Each link is (u,v,period,phase,travel), meaning departures from u to v are available at nonnegative integer times d with d % period == phase. Taking a departure at d arrives at d+travel. You may wait any nonnegative integer duration at any vertex, and may board immediately on arrival if the schedule allows it.

You are at source at absolute time start. Return the earliest absolute arrival time at target, or -1 if unreachable. Parallel links, self-loops and cycles are allowed. If source==target return start. Do not mutate links.

### Examples
- n=2, links=[(0,1,5,2,3)], source=0,target=1,start=3 -> 10 (next departure 7, arrival 10).
- Same link, start=2 -> 5.
- n=3, links=[(0,2,10,9,1),(0,1,1,0,2),(1,2,3,0,1)], source=0,target=2,start=0 -> 4 via vertex 1.
- n=2, links=[], source=0,target=1,start=0 -> -1.

### Constraints
- 1 <= n <= 100,000; 0 <= len(links) <= 200,000.
- 1 <= period, travel <= 10^9; 0 <= phase < period.
- 0 <= start <= 10^12; all endpoints valid.

Implement earliest_delivery(n,links,source,target,start). Aim for heap-based graph search without simulating every tick.
