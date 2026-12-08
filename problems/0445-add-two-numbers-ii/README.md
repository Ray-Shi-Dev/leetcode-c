# [445. Add Two Numbers II](https://leetcode.com/problems/add-two-numbers-ii/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Copy both lists into digit arrays, add column by column from the right with a carry, then build the result list with a dummy head and tail pointer.

O(n + m) time and space.

## Limits it relies on
`int A[100], B[100]` and `R[101]` match the 100-digit limit.

## How it is checked
Compared against schoolbook addition on reversed arrays. Edge cases: 100 nines + 100 nines (a 101-digit result), 100 nines + 1 in both orders. The follow-up says the input lists may not be reversed, so the test also checks both inputs are unchanged afterwards.
