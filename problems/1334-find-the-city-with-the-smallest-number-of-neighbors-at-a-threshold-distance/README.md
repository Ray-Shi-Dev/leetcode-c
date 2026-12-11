# [1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/)

**Medium** · [solution.c](solution.c) · [test.c](test.c)

## Approach
Floyd–Warshall: start from a distance table with 0 on the diagonal, each road in both directions and INF elsewhere, then let every city k in turn act as a stopover. Afterwards count, for each city, the others within the threshold. `count <= minCount` keeps the last city with the smallest count, which is the largest index on a tie.

O(n³) time, O(n²) space.

## Limits it relies on
`int dist[100][100]` matches n ≤ 100. `INF = 10⁸`, so `INF + INF` still fits in an `int`.

## How it is checked
Compared against Dijkstra run from every city, with the same tie rule. Edge cases: two cities with the road exactly at and just over the threshold, a 100-city path with every road at 10⁴, and a complete graph of 100 cities. Random graphs use n ≤ 12 with either small weights and thresholds (many ties) or full-range ones.

## Surviving mutants
Line 28 `<` → `<=`: an equal detour only rewrites the same distance. Line 7 `minCount = n + 1` → `n - 1` (two operator mutants): a city reaches at most n − 1 others, so city 0 still sets the first record. Listed in [tools/equivalent-mutants.txt](../../tools/equivalent-mutants.txt).
