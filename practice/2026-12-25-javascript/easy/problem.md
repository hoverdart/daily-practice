# Canceling Dispatch Signals

A dispatch console receives integer signal IDs. Two adjacent identical signals cancel each other. After a cancellation, newly adjacent equal signals also cancel. Process the stream in arrival order and return the final sequence of surviving IDs.

Implement `cancelSignals(ids)`. Return a new array; do not modify the input. IDs are safe integers from -10^9 to 10^9; 0 <= ids.length <= 200,000. Empty input is valid. Aim for linear time.

Examples:
- [4, 7, 7, 4, 9] -> [9]
- [1, 2, 1] -> [1, 2, 1]
- [0, 0, 0] -> [0]

Run: `node tests.js`.

Make a genuine attempt before opening reference/.
