#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "lc.h"
#include "solution.c"

/* Reference: best[t][v] = cheapest cost using exactly t flights, built layer
   by layer (no copy-and-merge of a running array); answer = min over t <= k+1. */
static int reference(int n, int (*f)[3], int m, int src, int dst, int k) {
    static long best[101][100];
    const long BIG = 1L << 40;
    for (int t = 0; t <= k + 1; t++)
        for (int v = 0; v < n; v++) best[t][v] = BIG;
    best[0][src] = 0;
    long ans = src == dst ? 0 : BIG;
    for (int t = 1; t <= k + 1; t++) {
        for (int e = 0; e < m; e++)
            if (best[t - 1][f[e][0]] < BIG && best[t - 1][f[e][0]] + f[e][2] < best[t][f[e][1]])
                best[t][f[e][1]] = best[t - 1][f[e][0]] + f[e][2];
        if (best[t][dst] < ans) ans = best[t][dst];
    }
    return ans < BIG ? (int)ans : -1;
}

static int F[4950][3];
static int *rows[4950];
static int cols[4950];

static int run(int n, int m, int src, int dst, int k, int want) {
    for (int e = 0; e < m; e++) { rows[e] = F[e]; cols[e] = 3; }
    int ref = reference(n, F, m, src, dst, k);
    int got = findCheapestPrice(n, rows, m, cols, src, dst, k);
    CHECK(got == ref);
    if (want != -2) CHECK(got == want);
    return got;
}

static int load(const int (*e)[3], int m) {
    for (int i = 0; i < m; i++) memcpy(F[i], e[i], sizeof F[i]);
    return m;
}

/* m distinct flights u -> v, u != v (LeetCode forbids repeats and self-loops) */
static int random_flights(int n, int m, int maxp) {
    static int pairs[9900][2];
    int p = 0;
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++)
            if (u != v) { pairs[p][0] = u; pairs[p][1] = v; p++; }
    for (int i = 0; i < m; i++) {
        int j = (int)rng_range(i, p - 1);
        int a = pairs[i][0], b = pairs[i][1];
        pairs[i][0] = pairs[j][0]; pairs[i][1] = pairs[j][1];
        pairs[j][0] = a; pairs[j][1] = b;
        F[i][0] = pairs[i][0]; F[i][1] = pairs[i][1];
        F[i][2] = (int)rng_range(1, maxp);
    }
    return m;
}

int main(void) {
    const int ex1[][3] = {{0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}};
    const int ex2[][3] = {{0, 1, 100}, {1, 2, 100}, {0, 2, 500}};
    lc_case = "example 1"; run(4, load(ex1, 5), 0, 3, 1, 700);
    lc_case = "example 2"; run(3, load(ex2, 3), 0, 2, 1, 200);
    lc_case = "example 3"; run(3, load(ex2, 3), 0, 2, 0, 500);

    /* constraints: 1 <= n <= 100, flights <= n(n-1)/2, price 1..10^4, k < n, src != dst */
    const int two[][3] = {{0, 1, 100}, {1, 2, 100}};
    lc_case = "only route needs one stop, k = 0"; run(3, load(two, 2), 0, 2, 0, -1);
    lc_case = "no flights out of src";            run(3, load(two, 2), 2, 0, 2, -1);
    lc_case = "100-city chain, k = 98, max prices";
    for (int i = 0; i < 99; i++) { F[i][0] = i; F[i][1] = i + 1; F[i][2] = 10000; }
    run(100, 99, 0, 99, 98, 990000);
    lc_case = "100-city chain, k = 97 is one short"; run(100, 99, 0, 99, 97, -1);
    rng_seed(787);
    lc_case = "100 cities, 4950 flights, k = 99";
    run(100, random_flights(100, 4950, 10000), 0, 99, 99, -2);

    int R = 20000, reach = 0;
    lc_case = "random flights";
    for (int r = 0; r < R; r++) {
        rng_seed(0x787u + (uint64_t)r);
        int n = (int)rng_range(2, 9);
        int m = (int)rng_range(0, n * (n - 1) / 2);
        random_flights(n, m, r % 2 ? 5 : 10000);
        int src = (int)rng_range(0, n - 1), dst;
        do dst = (int)rng_range(0, n - 1); while (dst == src);
        reach += run(n, m, src, dst, (int)rng_range(0, n - 1), -2) >= 0;
    }
    CHECK(reach > R / 4 && reach < R * 3 / 4); /* both outcomes exercised */
    report("0787 cheapest-flights-within-k-stops", 3, 5, R);
    return 0;
}
