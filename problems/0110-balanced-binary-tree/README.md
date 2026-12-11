# [110. Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)

**Easy** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Top-down: at each node compute the heights of both subtrees with a separate `height` function; if they differ by more than 1 return false, otherwise both subtrees must be balanced too.

O(n log n) time: the recursion only goes deeper below nodes that are already balanced, so each node's height is recomputed once per balanced ancestor level. O(h) call stack.

## Limits it relies on
None beyond the call stack: the deepest input is a 5000-node chain.

## How it is checked
Compared against a single post-order pass that returns -1 as soon as a subtree is unbalanced. Random trees come from two generators, arbitrary shapes and near-balanced ones with an occasional skewed split, and the test checks that both true and false come up more than 1000 times each. Edge cases: empty tree, 2- and 3-node chains, 5000-node chains in both directions, complete trees of 4095 and 5000 nodes.

## Surviving mutants
Line 15 `left > right` → `>=`: when the heights are equal both branches return the same value. Listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).

## Follow-up
A bottom-up version (the reference in `test.c`) is O(n).
