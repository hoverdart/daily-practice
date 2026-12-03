# Reasoning — Rotate the Maintenance Queue

## Recognition
In-place circular movement, large k, and preservation of relative order suggest reducing k modulo n and rearranging two blocks. An array gives constant-time indexing.

## Baselines
Repeatedly shift one position: O(n * (k mod n)) time, O(1) space. Copy to a second array at modular indices: O(n) time, O(n) space; violates the constraint.

## Optimal
Let d=k mod n, and write the array as AB where A has d elements. Reverse A, reverse B, then reverse the whole array: rev(A)rev(B) -> BA. Since reversing a reversal restores the original order, both blocks retain their order. The reversal helper maintains the invariant that positions outside [lo,hi] within the original interval are already placed. Each swap advances both endpoints. Three reversals visit at most 2n elements in total (counting each position once per reversal).

Example: [8,3 | 3,9,2] -> [3,8 | 2,9,3] -> [3,9,2,8,3].

Time O(n), auxiliary space O(1). Worst-case Omega(n) time because all positions may need to change.

## Mistakes
- Divide by zero for empty arrays; return first.
- Cast k to int before modulo; k can be enormous.
- Reverse inclusive endpoints incorrectly; prefix ends at d-1.
- Confuse left and right rotation. Right by d equals left by n-d.
- Do not use a variable-length auxiliary array: violates constant-space requirement.

## CS61B
Array-backed deques use modular indexing to avoid moving elements on each operation. Here the requirement is a physical rearrangement; reversal uses the array's random access. Connect to two-pointer invariants, reference mutation and cost models. In C the pointer is passed by value, but writing through it changes the caller's elements.

