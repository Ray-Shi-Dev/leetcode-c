# [933. Number of Recent Calls](https://leetcode.com/problems/number-of-recent-calls/)

**Easy** · [solution.c](solution.c) · [test.c](test.c)

## Approach
An array-backed queue: enqueue `t`, dequeue from the front while it is older than `t - 3000`, return the size.

Amortised O(1) per ping, O(calls) space.

## Limits it relies on
`data[10000]` covers the 10⁴ call limit; `front` never wraps.

## How it is checked
Compared against counting every past ping in `[t - 3000, t]`, including a ping exactly 3000 ms old (inclusive edge) and `t` near 10⁹.

## Surviving mutants
Line 33 `front < rear` → `<=`: `dequeue` is only ever called on a non-empty queue. Listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).
