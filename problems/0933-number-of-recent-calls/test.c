#include "lc.h"
#include "solution.c"

/* reference: count every past ping inside [t - 3000, t] */
static int hist[10000];

static int model(int n) {
    int t = hist[n - 1], c = 0;
    for (int i = 0; i < n; i++) c += hist[i] >= t - 3000;
    return c;
}

int main(void) {
    lc_case = "example 1";
    RecentCounter *rc = recentCounterCreate();
    int ex[] = {1, 100, 3001, 3002}, out[] = {1, 2, 3, 3};
    for (int i = 0; i < 4; i++) CHECK(recentCounterPing(rc, ex[i]) == out[i]);
    recentCounterFree(rc);

    /* constraints: 1 <= t <= 1e9, strictly increasing, at most 1e4 calls */
    lc_case = "1e4 calls 1 ms apart";
    rc = recentCounterCreate();
    for (int i = 1; i <= 10000; i++) CHECK(recentCounterPing(rc, i) == (i < 3001 ? i : 3001));
    recentCounterFree(rc);

    lc_case = "window edge exactly 3000";
    rc = recentCounterCreate();
    CHECK(recentCounterPing(rc, 1000) == 1);
    CHECK(recentCounterPing(rc, 4000) == 2);
    CHECK(recentCounterPing(rc, 4001) == 2);
    recentCounterFree(rc);

    lc_case = "t near 1e9";
    rc = recentCounterCreate();
    CHECK(recentCounterPing(rc, 999999999) == 1);
    CHECK(recentCounterPing(rc, 1000000000) == 2);
    recentCounterFree(rc);

    int R = 2000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x933u + (uint64_t)r);
        rc = recentCounterCreate();
        int calls = (int)rng_range(1, r % 100 ? 300 : 10000);
        int gap = r % 2 ? 50 : 3000;
        long long t = rng_range(1, 1000);
        for (int i = 0; i < calls && t <= 1000000000; i++) {
            hist[i] = (int)t;
            CHECK(recentCounterPing(rc, (int)t) == model(i + 1));
            t += rng_range(1, gap);
        }
        recentCounterFree(rc);
    }
    report("0933 number-of-recent-calls", 1, 3, R);
    return 0;
}
