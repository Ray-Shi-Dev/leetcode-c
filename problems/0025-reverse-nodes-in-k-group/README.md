# [25. Reverse Nodes in k-Group](https://leetcode.com/problems/reverse-nodes-in-k-group/)

**Hard** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Store the node addresses in an array, reverse each full block of k inside the array, then relink `next` pointers in array order. Reordering addresses instead of values satisfies the rule that values may not be modified.

O(n) time, O(n) extra space.

## Limits it relies on
`static ListNode *P[100000]` assumes n ≤ 10⁵ (limit is 5000). Being `static`, the function is not reentrant.

## How it is checked
The output must be the same node objects in the expected order, with each node's value unchanged. A solution that copies values around would pass a value-only check but fails this one.

## Surviving mutants
Line 42 `L < Rt` → `L <= Rt` swaps the middle slot with itself. Line 59 `i < n - 1` → `i <= n - 1` writes `P[n-1]->next`, which line 64 overwrites with `NULL`. Both are listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).

## Follow-up
The follow-up asks for O(1) extra memory (reverse pointers in place); not done here.
