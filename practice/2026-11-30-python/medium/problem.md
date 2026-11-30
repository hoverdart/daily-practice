# Length-Bounded Calibration Segments

A sensor produces signed integer corrections. Count the nonempty contiguous segments whose sum equals target and whose length lies in the inclusive range [lo, hi]. Count different index ranges separately, even if values are identical. Return an integer; do not mutate readings.

### Examples
- readings=[2,-2,2], target=2, lo=1, hi=3 -> 3 (the two single 2s and the whole array).
- readings=[0,0,0], target=0, lo=1, hi=2 -> 5.
- readings=[3,-2,1], target=1, lo=2, hi=2 -> 1.
- readings=[], target=0, lo=1, hi=3 -> 0.

### Constraints
- 0 <= len(readings) <= 200,000
- -10^9 <= reading <= 10^9; |target| <= 10^14
- 1 <= lo <= hi <= 200,000 (hi or lo may exceed the array length).

Implement count_bounded_segments(readings,target,lo,hi). Target expected O(n) time.
