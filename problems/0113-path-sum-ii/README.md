# [113. Path Sum II](https://leetcode.com/problems/path-sum-ii/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
DFS that keeps the current root-to-node path in an array. Each call adds its node and subtracts its value from the remaining sum; at a leaf with nothing left, the path is copied into a newly allocated answer row. The node is removed from the path before returning.

O(n · h) time including the copies, O(h) extra space plus the output.

## Limits it relies on
`int path[5000]` and the two `malloc(5000 …)` result arrays match the 5000-node limit (a tree has at most 2500 leaves, so at most 2500 answers). The path and result arrays are globals reset on each call, so the function is not reentrant.

## How it is checked
Compared against an iterative DFS with an explicit stack and depth-indexed prefix sums. Answers may come in any order, so both lists are sorted before comparing. Edge cases: empty tree, a 5000-node chain of zeros (one 5000-long path), a complete tree of zeros where all 2048 leaves match, the same tree with root −1000. Random trees use values −5..5 so that matching paths are common.
