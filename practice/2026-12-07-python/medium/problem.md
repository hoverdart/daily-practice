# Per-Sensor Quota Windows

A stream contains integer sensor IDs. Each sensor has a maximum permitted number of occurrences in any valid contiguous analysis window. The dictionary caps specifies overrides: any ID absent from caps has quota 1. A quota of zero prohibits that ID altogether.

Return the number of nonempty contiguous subarrays satisfying every sensor's quota. Count windows by their start and end indices, even if their contents are identical.

Implement `count_quota_windows(ids, caps) -> int`. Do not mutate either input.

## Examples
- ids=[1,2,1], caps={} → 5: the three singletons and two length-two windows.
- ids=[1,1,1], caps={1:2} → 5.
- ids=[1,2,1], caps={2:0} → 2: only the two separate windows containing a single 1.
- ids=[1,2,1,2], caps={1:2,2:1} → 8.

## Constraints
- 0 <= len(ids), len(caps) <= 200,000.
- IDs and keys are signed integers in [-10^9,10^9].
- Quotas are integers in [0,200,000].
- Aim for O(n) expected time and O(n) auxiliary space or better; the result can exceed 32-bit range.

Run `python tests.py`. The starter intentionally raises NotImplementedError.
