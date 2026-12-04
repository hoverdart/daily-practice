# Dispatch Prefix Census

**Easy · 15–25 minutes**

A dispatcher stores a list of lowercase routing codes. For each requested prefix, return how many stored codes begin with that prefix. Duplicate codes represent separate records and must be counted separately. Empty codes and empty prefixes are allowed; every code starts with the empty prefix.

Implement `prefixLoads(words, queries)` in JavaScript. Return an array of integers in query order. Do not modify either input.

## Examples

- `words = ["","a","ab","ab","b"], queries = ["","a","ab","abc","b","z"]` → `[5,3,2,0,1,0]`.
- `words = [], queries = ["","a"]` → `[0,0]`.
- `words = ["abc","ab","a"], queries = ["abc","ab","a",""]` → `[1,2,3,3]`.

## Constraints

- 0 ≤ words.length, queries.length ≤ 200,000.
- Each string consists only of ASCII lowercase letters a–z; empty strings allowed.
- Total characters across both arrays ≤ 1,000,000.
- Aim for time linear in the total input size (including the number of strings and queries).

Run `node tests.js` from this folder.
