# Exclusive Lab Rosters — Easy

Two labs export their participant IDs as sorted nondecreasing arrays. Duplicates within either export are possible. Produce the IDs present in exactly one lab, once each, in ascending order. An ID present in both is excluded regardless of multiplicity.

```c
int exclusive_ids(const int *a,int n,const int *b,int m,int *out);
```

- 0 <= n,m <= 100000; IDs are arbitrary signed int values.
- Inputs are read-only; a and b may be NULL if their lengths are zero.
- The caller supplies a separate writable buffer out of capacity n+m (may be NULL if n+m=0).
- Return the number of entries written. Do not allocate another array.
- Target O(n+m) time and O(1) extra space excluding output.

Examples:
- [1,1,3,5,5] and [1,2,2,5,9] -> [2,3,9], return 3.
- [2,2] and [] -> [2], return 1.
- [1,1] and [1] -> [], return 0.

Explain why the result is sorted and why neither input needs to be revisited.
