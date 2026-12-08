# [155. Min Stack](https://leetcode.com/problems/min-stack/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
A second stack holds the running minimums. A value is pushed onto it when it is `<=` the current minimum, so duplicate minimums are counted and popping one copy keeps the other.

O(1) per operation, O(n) space.

## Limits it relies on
`MAX_SIZE 30005` covers the 3·10⁴ call limit; a push beyond that is silently dropped.

## How it is checked
Random push/pop/top/getMin sequences against a plain array with a linear-scan minimum. A third of the runs draw values from a range of 11 so duplicate minimums are frequent; the rest use the full `int` range.

## Surviving mutants
Both mutations of the full-stack guard on line 31 (`>=` → `>`, `- 1` → `+ 1`): 3·10⁴ calls never reach index 30004. Both are listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).
