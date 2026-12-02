# Live Alert Stack Spread

A controller receives a sequence of operations on a stack of active sensor alerts. Each alert has a signed integer severity. A spread query asks for the maximum severity minus the minimum severity among the currently active alerts.

Implement `std::vector<long long> alertSpreads(const std::vector<std::pair<char,int>>& ops)` in solution.cpp. Each pair is one operation:
- ('P', x): push severity x.
- ('O', 0): pop the most recently pushed active severity.
- ('Q', 0): append the current spread to the output vector.

All pops and queries occur when the stack is nonempty. The second field of non-push operations is ignored. Input is unchanged. Return one answer per query in chronological order. The stack starts empty.

Constraints: 0–200,000 operations; x may be any signed 32-bit integer. A spread may exceed INT_MAX. Aim for O(n) total time and O(h) auxiliary space excluding the output, where h is maximum stack height.

Examples:
- [('P',4),('P',-2),('Q',0),('P',9),('Q',0),('O',0),('Q',0)] → [6,11,6].
- [('P',7),('P',7),('O',0),('Q',0)] → [0].
- [('P',-2147483648),('P',2147483647),('Q',0)] → [4294967295].
- [] → [].

Run `g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o /tmp/practice-test && /tmp/practice-test`.
