# leetcode-c

[![ci](https://github.com/Ray-Shi-Dev/leetcode-c/actions/workflows/ci.yml/badge.svg)](https://github.com/Ray-Shi-Dev/leetcode-c/actions/workflows/ci.yml)

LeetCode problems I solved in C. Each `solution.c` is the accepted submission, unchanged. The judge only runs its own hidden cases, so every solution is checked again here: tens of thousands of random inputs against a reference model, run under AddressSanitizer, UBSan and Valgrind. Mutation testing then confirms the tests actually catch bugs.

| # | Problem | Level | Pattern | Time | Space | Random cases | Mutants caught |
|---:|---|---|---|---|---|---:|---:|
| 19 | [Remove Nth Node From End of List](problems/0019-remove-nth-node-from-end-of-list) | Medium | Linked list, dummy head | O(n) | O(1) | 5,000 | 6 / 6 |
| 20 | [Valid Parentheses](problems/0020-valid-parentheses) | Easy | Stack | O(n) | O(n) | 20,000 | 27 / 27 |
| 25 | [Reverse Nodes in k-Group](problems/0025-reverse-nodes-in-k-group) | Hard | Linked list, relink by address | O(n) | O(n) | 3,000 | 18 / 18 ¹ |
| 94 | [Binary Tree Inorder Traversal](problems/0094-binary-tree-inorder-traversal) | Easy | Tree, DFS | O(n) | O(h) | 5,000 | 1 / 1 |
| 110 | [Balanced Binary Tree](problems/0110-balanced-binary-tree) | Easy | Tree, recursive height | O(n log n) | O(h) | 6,000 | 8 / 8 ¹ |
| 113 | [Path Sum II](problems/0113-path-sum-ii) | Medium | Tree, DFS with backtracking | O(n·h) | O(h) | 6,000 | 13 / 13 |
| 144 | [Binary Tree Preorder Traversal](problems/0144-binary-tree-preorder-traversal) | Easy | Tree, DFS | O(n) | O(h) | 5,000 | 3 / 3 |
| 145 | [Binary Tree Postorder Traversal](problems/0145-binary-tree-postorder-traversal) | Easy | Tree, DFS | O(n) | O(h) | 5,000 | 3 / 3 |
| 155 | [Min Stack](problems/0155-min-stack) | Medium | Stack, auxiliary min stack | O(1) / op | O(n) | 2,000 runs | 10 / 10 ¹ |
| 189 | [Rotate Array](problems/0189-rotate-array) | Medium | Array, index mapping | O(n) | O(n) | 5,000 | 6 / 6 |
| 445 | [Add Two Numbers II](problems/0445-add-two-numbers-ii) | Medium | Linked list, carry | O(n+m) | O(n+m) | 5,000 | 27 / 27 |
| 787 | [Cheapest Flights Within K Stops](problems/0787-cheapest-flights-within-k-stops) | Medium | Graph, Bellman–Ford, k + 1 rounds | O(k·(n+E)) | O(n) | 20,000 | 17 / 17 ¹ |
| 933 | [Number of Recent Calls](problems/0933-number-of-recent-calls) | Easy | Queue, sliding window | O(1) amortised | O(n) | 2,000 runs | 5 / 5 ¹ |
| 1334 | [Find the City With the Smallest Number of Neighbors at a Threshold Distance](problems/1334-find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance) | Medium | Graph, Floyd–Warshall | O(n³) | O(n²) | 20,000 | 25 / 25 ¹ |
| 1382 | [Balance a Binary Search Tree](problems/1382-balance-a-binary-search-tree) | Medium | Tree, inorder + rebuild from middle | O(n) | O(n) | 3,000 | 10 / 10 |

¹ Equivalent mutants left out of the count: 2 in #25, 1 in #110, 2 in #155, 1 in #787, 1 in #933, 3 in #1334. Each is explained in that problem's notes.

Problem statements are not copied here; each title links to the notes, which link to LeetCode.

## How a solution is checked

```mermaid
flowchart LR
    S["solution.c<br/>accepted, unchanged"] --> T
    subgraph T["test.c"]
        direction TB
        E["LeetCode examples"]
        B["constraint edges<br/>smallest and largest legal input"]
        R["random inputs vs reference model<br/>fixed seeds"]
    end
    T --> A["gcc + clang<br/>ASan · UBSan · LSan"]
    T --> V["Valgrind"]
    S -. "flip one operator<br/>at a time" .-> M["mutation run<br/>every mutant must fail a test"]
```

**Reference model.** Each test has a second, deliberately simple implementation of the problem, and both get the same inputs. Where possible the reference uses a different algorithm, so a shared mistake is unlikely: #20 is checked by repeatedly deleting adjacent pairs, the three traversals by an iterative walk with an explicit stack. Inputs stay inside LeetCode's stated constraints. A failure prints the case and the seed that reproduces it.

**Constraint edges.** The smallest and largest inputs the constraints allow: 100-node chains for the recursive traversals, a 101-digit sum in #445, 10⁴ opening brackets in #20, a 10⁵-element rotation with k = n in #189.

**Structure, not just values.** #25 forbids changing node values, so its test checks that the output is the same node objects in the right order. #19 checks no node was copied. #445 checks the input lists are left untouched, as its follow-up requires.

**Memory.** Every test is built with AddressSanitizer and UndefinedBehaviorSanitizer under gcc and clang, and run again under Valgrind. Out-of-bounds access, use-after-free, leaks or signed overflow anywhere fail the build.

**Mutation testing.** [`tools/mutate.py`](tools/mutate.py) changes one operator at a time in `solution.c` (`<` to `<=`, `+ 1` to `- 1`, `&&` to `||`, …), rebuilds and reruns the test. 179 of 189 mutants are caught. The other 10 cannot change behaviour, for example swapping an element with itself when the two indices meet in #25. They are listed with reasons in [`tools/equivalent-mutants.txt`](tools/equivalent-mutants.txt), and CI fails on any survivor not on that list.

## Limits the solutions rely on

Fixed-size buffers sized from the problem's constraints. Fine for the judge; these are the places to change first if the code were reused elsewhere.

| # | Buffer | Covers |
|---:|---|---|
| 20 | `char stack[10005]` | length ≤ 10⁴ |
| 25 | `static ListNode *P[100000]` | n ≤ 5000; `static` also makes it non-reentrant |
| 94 · 144 · 145 | `malloc(100 * sizeof(int))` | ≤ 100 nodes |
| 113 | `int path[5000]`, `malloc(5000 …)` result arrays, globals | ≤ 5000 nodes; not reentrant |
| 155 | two `int[30005]` stacks | ≤ 3·10⁴ calls |
| 445 | `int A[100], B[100], R[101]` | ≤ 100 digits per number |
| 787 | `int dist[100], temp[100]`, `INF = 10⁸` | n ≤ 100; dearest route 99 × 10⁴ |
| 933 | `int data[10000]`, no wrap-around | ≤ 10⁴ calls |
| 1334 | `int dist[100][100]`, `INF = 10⁸` | n ≤ 100; `INF + INF` fits in `int` |
| 1382 | `malloc(10000 * sizeof(int))` | ≤ 10⁴ nodes |

## Run it

```sh
make test               # gcc, sanitizers on
make test CC=clang
make valgrind
python3 tools/mutate.py
```

```
problems/<id>-<slug>/
    solution.c     accepted submission
    test.c         examples, edges, random cases vs reference
    README.md      approach, complexity, limits, follow-ups
include/           ListNode / TreeNode as LeetCode defines them, PRNG, list and tree helpers
tools/             mutation testing
```
