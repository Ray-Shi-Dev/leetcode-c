# [145. Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/)

**Easy** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Same shape as 94 with the write moved after both recursive calls.

O(n) time, O(h) call stack.

## Limits it relies on
Output buffer of 100 ints, matching the 100-node limit.

## How it is checked
Same driver as 94. The reference uses the one-stack postorder walk (track the last visited node), which is the version most often written wrong, so it is checked on the examples too.
