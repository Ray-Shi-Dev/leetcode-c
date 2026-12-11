# [1382. Balance a Binary Search Tree](https://leetcode.com/problems/balance-a-binary-search-tree/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
An inorder walk writes the values in sorted order into an array. The middle element becomes the root, and the left and right halves are built the same way recursively.

O(n) time and space.

## Limits it relies on
`malloc(10000 * sizeof(int))` matches the 10⁴-node limit.

## How it is checked
Many balanced trees are valid answers, so the test checks properties instead of one expected tree: the result's inorder sequence equals the input's, every node is balanced, and the input tree is left untouched. Inputs are BSTs built by inserting distinct values in random order, plus 10⁴-node chains in both directions.
