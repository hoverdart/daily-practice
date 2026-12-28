# Shelf Range Counts — Easy

A warehouse keeps a sorted list of shelf identifiers, one entry per physical copy. Several copies can share the same identifier. For each inclusive identifier range, return how many copies lie in that range.

Implement `shelf_counts(ids, ranges)` returning a list of counts in query order. Do not modify inputs. IDs are sorted in nondecreasing order; each query is a pair (lo, hi) with lo <= hi. Empty inputs are allowed.

Example: ids = [1,2,2,5], ranges = [(2,2),(0,3),(6,9)] returns [2,3,0]. Duplicate copies count separately.

Constraints: 0 <= len(ids), len(ranges) <= 200,000; identifiers and endpoints are integers in [-10^9,10^9]. Aim for a running time substantially better than scanning all IDs for each query. You may use the Python standard library.

Run `python tests.py`. Record your attempt before opening reference/.
