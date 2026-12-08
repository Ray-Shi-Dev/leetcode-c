#include "lc.h"
#include "solution.c"

/* reference: element that ends at i came from (i - k) mod n */
static void model(const int *in, int n, int k, int *out) {
    for (int i = 0; i < n; i++)
        out[i] = in[((i - k) % n + n) % n];
}

static int buf[100000], want[100000];

static void run(const int *in, int n, int k) {
    memcpy(buf, in, (size_t)n * sizeof *in);
    model(in, n, k, want);
    rotate(buf, n, k);
    CHECK(same(buf, want, n));
}

int main(void) {
    lc_case = "example 1";
    run((int[]){1, 2, 3, 4, 5, 6, 7}, 7, 3);
    CHECK(same(buf, (int[]){5, 6, 7, 1, 2, 3, 4}, 7));
    lc_case = "example 2";
    run((int[]){-1, -100, 3, 99}, 4, 2);
    CHECK(same(buf, (int[]){3, 99, -1, -100}, 4));

    /* constraints: 1 <= n <= 1e5, int range values, 0 <= k <= 1e5 */
    static int big[100000];
    for (int i = 0; i < 100000; i++) big[i] = i % 2 ? INT32_MAX : INT32_MIN;
    lc_case = "n=1";             run((int[]){42}, 1, 100000);
    lc_case = "k=0";             run(big, 100000, 0);
    lc_case = "k=n";             run(big, 100000, 100000);
    lc_case = "max n, k=n-1";    run(big, 100000, 99999);

    int R = 5000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x189u + (uint64_t)r);
        int n = (int)rng_range(1, r % 50 ? 64 : 100000);
        int k = (int)rng_range(0, 100000);
        static int in[100000];
        for (int i = 0; i < n; i++) in[i] = (int)rng_range(INT32_MIN, INT32_MAX);
        run(in, n, k);
    }
    report("0189 rotate-array", 2, 4, R);
    return 0;
}
