# Longest Deduplication Budget Window

**Medium · 25–40 minutes**

A telemetry processor must select a contiguous window of event IDs. Within the chosen window it retains exactly one occurrence of every ID that appears, deleting the others. Deleting an occurrence of ID x costs penalties.get(x), a positive integer independent of position. The total deletion cost must not exceed budget.

Implement `longestDedupWindow(events, penalties, budget)`. Return `[start,endExclusive]` for the longest feasible original window. Break ties by the smallest start index. Return `[0,0]` for empty input. Do not modify events or penalties. IDs are arbitrary strings and penalties is a Map containing every ID in events.

## Examples

- `events = ["a","b","b","a","c"], penalties = new Map([["a",5],["b",2],["c",8]]), budget = 2` → `[1,5]`. Window ["b","b","a","c"] costs 2; the full window costs 7.
- `events = ["a","b","a","b"], penalties = new Map([["a",5],["b",2]]), budget = 0` → `[0,2]`. All longest feasible windows have length two; choose the earliest.
- `events = ["a","a","a","a"], penalties = new Map([["a",5]]), budget = 10` → `[0,3]`.

## Constraints
- 0 ≤ events.length ≤ 200,000.
- Each ID is a string of at most 32 UTF-16 code units, including possibly empty.
- 1 ≤ penalty ≤ 1,000,000,000; 0 ≤ budget ≤ 200,000,000,000,000; all integer arithmetic is within JavaScript's safe integer range.
- Aim for expected O(n) time.

Run `node tests.js` from this folder.
