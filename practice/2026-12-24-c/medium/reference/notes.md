# Stable Sample Block — review

## Recognition and brute force
Contiguous longest valid block; extending cannot decrease heavy count and removing cannot increase it. This monotonicity makes a variable-length sliding window appropriate. Brute force enumerate starts and ends and maintain a frequency table per start, O(n^2+nU) time, O(U) space. Recounting from scratch is even more expensive.

## Invariants and optimization
freq[x] is exactly the number of x in [left,right]; heavy counts IDs with freq>=3, not the number of samples from heavy IDs. Adding x increments heavy only on 2->3; removing x decrements only on 3->2. After each shrinking phase the window is valid, and left is the earliest valid start for this right. Any earlier start discarded previously remains invalid upon extension. Therefore the window is longest for that right; taking the maximum is globally correct.
For [1,1,1,2,2,2], k=1, the sixth sample makes two heavy IDs, so remove the first 1 and restore validity with length 5.
Each pointer advances at most n times. O(n+U) time including calloc initialization; O(U) space. For sparse arbitrary IDs, a hash table would trade expected O(n) processing for more implementation complexity.
Common mistakes: counting every occurrence after the third, testing the wrong pre/post-decrement value, resetting the entire window on a violation, moving left without decrementing, forgetting k=0 or n=0, leaving allocated memory unfreed. In C, calloc gives zero-initialized counters; always check allocation and free once. The post-decrement condition compares the old frequency.
CS61B: arrays as direct-address tables, HashMap semantics, amortized analysis, state invariants and edge-case tests.
After review, trace the transition 2->3->4->3->2 and explain why heavy changes twice, not four times.
