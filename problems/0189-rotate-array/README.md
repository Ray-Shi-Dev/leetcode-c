# [189. Rotate Array](https://leetcode.com/problems/rotate-array/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Write each element to `(i + k) % n` in a temporary buffer, then copy back. The modulo also handles k ≥ n.

O(n) time, O(n) extra space.

## Limits it relies on
`malloc` result is not checked.

## How it is checked
Compared against the inverse mapping (`out[i] = in[(i - k) mod n]`), including n = 1 with k = 10⁵, k = 0, k = n and n = 10⁵.

## Follow-up
The follow-up asks for O(1) extra space (three reversals); not done here.
