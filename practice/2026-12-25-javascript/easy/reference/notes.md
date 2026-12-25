# Reference notes — Canceling Dispatch Signals

Read only after your own attempt.

## Recognition
Only the newest surviving signal can interact with the next input. This is a last-in-first-out dependency, not a frequency-counting problem.

## Brute force versus optimal
Repeatedly scan for adjacent equal values and splice them away. Each cancellation can trigger another scan and shift array elements, giving O(n²) time. Instead maintain an array as a stack: if its top equals the new signal, pop; otherwise push.

## Invariant and correctness
After each prefix, the stack is precisely that prefix's reduced sequence and contains no adjacent equal pair. Appending one signal can create only a pair with the former top. Removing that pair restores a previously reduced prefix. Induction establishes the result, including nested cancellations.

## Complexity
O(n) amortized time under standard dynamic-array assumptions, O(n) worst-case returned stack storage; O(1) additional state beyond the result. Reading n elements is necessary in the worst case.

## Common mistakes
Using a Set loses order and nonadjacent duplicates. A forward splice loop can skip a newly created pair. Check stack length explicitly; 0 is a valid ID. Never mutate the input.

## CS61B
Array-backed stacks, LIFO, geometric resizing/amortization, representation invariants, and edge-case tests. Compare ArrayDeque push/pop semantics in Java.
