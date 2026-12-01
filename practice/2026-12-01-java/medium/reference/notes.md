# Reasoning — Smallest Diverse Recovery Block

## Recognition
Contiguous range, minimum length, and two quotas that cannot decrease when extending a window. That monotonicity signals expand-until-valid, shrink-while-valid. Negative ID values are labels, not numerical contributions to a sum.

## Baseline vs optimal
Enumerate every start and extend right, incrementally maintaining a frequency map and repeated-ID count: O(n²) expected time, O(u) space (u distinct IDs). Rebuilding each map from scratch is worse. Instead advance one right endpoint across the array and shrink left while both quotas hold. Record the answer before removing the left element.

## Invariants and proof
counts contains exactly the positive frequencies in [left,right]; its size is the number of distinct IDs. repeated is the number of counts >=2. On insertion, only 1→2 increases repeated. On deletion, only 2→1 decreases it; 1→0 removes the map key. For any right, shrink until invalid; all qualifying left endpoints inspected in this process are candidates. An already discarded left endpoint had a valid window at an earlier right, and revisiting it at a later right cannot shorten that earlier answer. Any further shrinking of an invalid window cannot restore validity. Thus no better window is skipped.

## Complexity
Expected O(n) time under standard hash-map assumptions: each index enters once and exits at most once. O(u) extra space; map entries with zero counts must be removed. Worst-case hashing depends on implementation and key behavior. Ω(n) worst-case input inspection is necessary.

## Common mistakes
Counting every duplicate rather than distinct repeated IDs; changing repeated on 2→3 or 3→2; leaving zero-frequency entries so size is wrong; resetting left instead of shrinking; recording after deletion; assuming R ≤ D; forgetting D>=1 prevents empty windows qualifying. Use getOrDefault, put, remove, and size; a Java HashMap is not a Python defaultdict.

## CS61B connections
Hash tables, expected constant-time updates, load factor, two-index array traversal, amortized reasoning (each index removed only once), invariants and test-driven design.
