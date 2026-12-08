# [94. Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/)

**Easy** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Recursive left, node, right, appending into a caller-owned array through a shared counter.

O(n) time, O(h) call stack.

## Limits it relies on
`malloc(100 * sizeof(int))` assumes at most 100 nodes (the stated limit).

## How it is checked
Compared against an iterative traversal with an explicit stack (`include/traversal.h`), on random tree shapes and on 100-node left and right chains (deepest recursion the constraints allow).

## Follow-up
The follow-up asks for an iterative version; not done here.
