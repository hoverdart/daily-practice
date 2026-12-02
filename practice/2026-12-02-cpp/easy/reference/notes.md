# Reasoning — Live Alert Stack Spread

## Recognition signals
LIFO deletion plus repeated aggregate queries. A plain running minimum/maximum loses history when the extremal element is popped. A stack can save an aggregate snapshot at every depth.

## Brute force → optimal
Store ordinary values and scan for min/max on each query: O(h) per query, O(nh) worst-case time, O(h) auxiliary space. Two heaps with lazy deletion would work but add logarithmic overhead and bookkeeping. Instead every push records the extrema of the previous frame combined with the new value. On pop, the previous snapshot is automatically restored. No actual severity values need to be retained because the only operations are push, pop and query.

## Invariant and proof
Frame i holds the minimum and maximum among the first i+1 active alerts. The first push creates a correct singleton. Each next push extends the previous correct aggregate with exactly one value. Pop discards only the last frame, leaving the previous correct prefix. The top frame therefore answers every query correctly. Duplicate extreme values need no special treatment.

## Complexity
O(n) total amortized time: each operation is O(1) amortized including vector growth. O(h) auxiliary storage and O(q) output. Reading n operations is already Omega(n), so the time bound is optimal.

## Common mistakes
- Tracking just a global min/max and forgetting restoration on pop.
- Subtracting two ints before promoting to long long (signed overflow).
- Reading back() on an empty stack; the input guarantees legal operations but the first push needs its own case.
- Keeping references to vector elements across push_back, which can invalidate them.

## CS61B connections
LIFO ADTs, array-backed stack resizing and amortized analysis, representation invariants, and testing duplicate keys and extreme integer values. The same technique works for any constant-size aggregate that can be extended from a prefix.
