# [787. Cheapest Flights Within K Stops](https://leetcode.com/problems/cheapest-flights-within-k-stops/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Bellman–Ford limited to k + 1 rounds (k stops = at most k + 1 flights). Each round copies `dist` into `temp`, relaxes every flight by reading `dist` and writing `temp`, then copies `temp` back. Reading the previous round's array is what stops one round from chaining two flights.

O(k · (n + E)) time, O(n) space.

## Limits it relies on
`int dist[100], temp[100]` match n ≤ 100. `INF = 10⁸` is above the most expensive possible route (99 flights × 10⁴).

## How it is checked
Compared against a layered table where `best[t][v]` is the cheapest cost using exactly t flights, taking the minimum over t ≤ k + 1. Edge cases: a route that needs one more stop than allowed, no flights out of `src`, a 100-city chain at maximum prices with k = 98 and with k = 97 (one short), and 100 cities with all 4950 flights. Random cases use n ≤ 9, either small prices (many ties) or full-range prices, and the test checks that reachable and unreachable answers both appear often.

## Surviving mutants
Line 19 `dist[u] + w < temp[v]` → `<=`: an equal price only writes the value `temp[v]` already holds. Listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).
