# Solution notes

## Recognition signals
Contiguous windows, upper bounds on counts, and a request to count every valid window. Removing elements cannot create a quota violation; extending an invalid window cannot repair it. These monotonic properties are the sliding-window signal.

## Brute force to optimal
Enumerating all O(n²) windows and recounting their contents costs O(n³) worst case. Incrementally maintaining a frequency map for each fixed start gives expected O(n²). Instead keep a single moving left boundary and a dictionary of counts for the current window.

Before adding ids[right], the window is valid. Only x=ids[right] increases in frequency. While its count exceeds caps.get(x,1), remove the leftmost element and advance left, even if that element is not x. Delete zero-count keys. Once valid, every suffix of the window is valid: there are right-left+1 such nonempty suffixes. An empty window contributes zero.

## Worked example
For ids=[1,2,1,2] and caps={1:2,2:1}:
- r=0: [1], left=0, adds 1.
- r=1: [1,2], left=0, adds 2.
- r=2: [1,2,1], left=0, adds 3.
- r=3: count of 2 becomes two. Remove 1 then 2; left=2, window=[1,2], adds 2.
Total=8.

## Invariant and proof
After processing r, counts contains precisely the positive frequencies of ids[left:r+1], and left is the earliest valid start (or r+1 if none). Initially the window is empty. Any start previously discarded was invalid at r-1; extending it cannot fix a count upper bound. During shrinking each discarded start is still invalid. Once the new element's violation is removed, all quotas hold because other counts could only decrease. Thus exactly the starts left through r are valid. Counting by right endpoint partitions the answer without duplication.

## Complexity
Each element enters once and leaves at most once. Expected O(n) time with ordinary hash-map assumptions; O(d) auxiliary space for at most d distinct IDs in the largest maintained window (O(n) worst case). The input caps dictionary is not copied. Reading every stream element is necessary in the worst case. The maximum result is n(n+1)/2, so use wide integers in C/Java; Python int handles it.

## Common mistakes
- Resetting the entire window after a violation instead of advancing left.
- Using if instead of while, missing earlier unrelated IDs.
- Using caps[x] for an unspecified ID or assuming its quota is unlimited.
- Keeping zero keys then reading counts[x] after deleting x; use get(x,0).
- Counting only one valid window per right endpoint, or counting an empty one.
- Applying this argument to negative-number sum constraints where removal is not monotonic.

## CS61B connection
HashMap operations and expected lookup cost, queue-like FIFO removal via array indexing, loop invariants, amortized cost. Python get(key, default) does not insert a key; del removes one. Explain the map invariant before typing.
