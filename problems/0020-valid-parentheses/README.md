# [20. Valid Parentheses](https://leetcode.com/problems/valid-parentheses/)

**Easy** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Push every opening bracket; on a closing bracket the top must be its partner, otherwise the string is invalid. Valid means the stack ends empty.

O(n) time, O(n) space.

## Limits it relies on
`char stack[10005]` assumes length ≤ 10⁴ (the stated limit).

## How it is checked
Compared against a different algorithm: delete adjacent matched pairs until nothing changes. Half the random strings are generated balanced (then sometimes one character is flipped), because uniformly random strings are almost never valid and would only exercise the `false` path.
