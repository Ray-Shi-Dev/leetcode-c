#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "lc.h"
#include "solution.c"

/* Reference: plain O(n^2) Dijkstra from every city (a different algorithm
   from Floyd-Warshall), then count and break ties toward the larger index. */
static int reference(int n, int (*E)[3], int m, int th) {
    static long w[100][100];
    const long BIG = 1L << 40;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) w[i][j] = BIG;
    for (int e = 0; e < m; e++) {
        w[E[e][0]][E[e][1]] = E[e][2];
        w[E[e][1]][E[e][0]] = E[e][2];
    }
    int best = 1 << 30, ans = -1;
    for (int s = 0; s < n; s++) {
        long d[100]; bool done[100] = {false};
        for (int i = 0; i < n; i++) d[i] = BIG;
        d[s] = 0;
        for (int it = 0; it < n; it++) {
            int u = -1;
            for (int i = 0; i < n; i++)
                if (!done[i] && (u < 0 || d[i] < d[u])) u = i;
            done[u] = true;
            for (int v = 0; v < n; v++)
                if (w[u][v] < BIG && d[u] + w[u][v] < d[v]) d[v] = d[u] + w[u][v];
        }
        int c = 0;
        for (int i = 0; i < n; i++) c += i != s && d[i] <= th;
        if (c < best || (c == best && s > ans)) { best = c; ans = s; }
    }
    return ans;
}

static int E[4950][3];
static int *rows[4950];
static int cols[4950];

static int run(int n, int m, int th, int want) {
    for (int e = 0; e < m; e++) { rows[e] = E[e]; cols[e] = 3; }
    int ref = reference(n, E, m, th);
    int got = findTheCity(n, rows, m, cols, th);
    CHECK(got == ref);
    if (want >= 0) CHECK(got == want);
    return got;
}

static int load(const int (*e)[3], int m) {
    for (int i = 0; i < m; i++) memcpy(E[i], e[i], sizeof E[i]);
    return m;
}

/* m distinct undirected roads u < v */
static int random_roads(int n, int m, int maxw) {
    static int pairs[4950][2];
    int p = 0;
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++) { pairs[p][0] = u; pairs[p][1] = v; p++; }
    for (int i = 0; i < m; i++) {
        int j = (int)rng_range(i, p - 1);
        int a = pairs[i][0], b = pairs[i][1];
        pairs[i][0] = pairs[j][0]; pairs[i][1] = pairs[j][1];
        pairs[j][0] = a; pairs[j][1] = b;
        E[i][0] = pairs[i][0]; E[i][1] = pairs[i][1];
        E[i][2] = (int)rng_range(1, maxw);
    }
    return m;
}

int main(void) {
    const int ex1[][3] = {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}};
    const int ex2[][3] = {{0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}};
    lc_case = "example 1"; run(4, load(ex1, 4), 4, 3);
    lc_case = "example 2"; run(5, load(ex2, 6), 2, 0);

    /* constraints: 2 <= n <= 100, 1 <= edges <= n(n-1)/2, weights and threshold 1..10^4 */
    const int one[][3] = {{0, 1, 10000}};
    lc_case = "two cities, one road at the threshold"; run(2, load(one, 1), 10000, 1);
    lc_case = "two cities, one road past the threshold"; run(2, load(one, 1), 9999, 1);
    lc_case = "100-city path, every road 10^4";
    for (int i = 0; i < 99; i++) { E[i][0] = i; E[i][1] = i + 1; E[i][2] = 10000; }
    run(100, 99, 10000, 99);
    rng_seed(1334);
    lc_case = "complete graph, 100 cities, 4950 roads";
    run(100, random_roads(100, 4950, 10000), 10000, -1);

    int R = 20000;
    lc_case = "random roads";
    for (int r = 0; r < R; r++) {
        rng_seed(0x1334u + (uint64_t)r);
        int n = (int)rng_range(2, 12);
        int m = (int)rng_range(1, n * (n - 1) / 2);
        random_roads(n, m, r % 2 ? 6 : 10000);
        run(n, m, (int)rng_range(1, r % 2 ? 12 : 10000), -1);
    }
    report("1334 find-the-city", 2, 4, R);
    return 0;
}
