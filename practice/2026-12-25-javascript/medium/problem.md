# Shortest Audit Evidence Span

An audit log is an array of integer event IDs. An auditor supplies another array of IDs, possibly with duplicates. Find the shortest contiguous slice of the log that contains every requested ID at least as many times as it appears in the request.

Implement `shortestAuditSpan(log, required)`. Return [start, endExclusive]. Among equal-length valid slices, choose the earliest start. Return [-1,-1] if impossible, and [0,0] for an empty request. Inputs must not be mutated. Each array has at most 200,000 safe integer IDs in [-10^9,10^9]. Aim for expected O(n+m) time.

Examples:
- log=[4,1,2,1,9], required=[1,1,2] -> [1,4]
- log=[1,2,9,1,2], required=[1,2] -> [0,2]
- log=[1,2], required=[1,1] -> [-1,-1]

Run: `node tests.js`.

Make a genuine attempt before opening reference/.
