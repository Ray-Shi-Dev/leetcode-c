# [19. Remove Nth Node From End of List](https://leetcode.com/problems/remove-nth-node-from-end-of-list/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Count the nodes in one pass, then walk `sz - n` steps from a dummy node placed before the head and unlink the next node. The dummy removes the special case of deleting the head.

O(sz) time, O(1) extra space.

## Limits it relies on
None beyond the input itself.

## How it is checked
Values match a model that deletes index `sz - n` from an array, and every surviving node is one of the original node objects (nothing copied or reallocated). The removed node is freed by the solution; ASan would report a double free or a leak otherwise.

## Follow-up
The one-pass version (two pointers `n` apart) is the follow-up; not done here.
