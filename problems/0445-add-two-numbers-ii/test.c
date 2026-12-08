#include "lc.h"
#include "solution.c"

/* reference: schoolbook addition on reversed digit arrays */
static int model(const int *a, int n, const int *b, int m, int *out) {
    int ra[101] = {0}, rb[101] = {0}, rs[102];
    for (int i = 0; i < n; i++) ra[i] = a[n - 1 - i];
    for (int i = 0; i < m; i++) rb[i] = b[m - 1 - i];
    int len = (n > m ? n : m), c = 0;
    for (int i = 0; i < len; i++) {
        int s = ra[i] + rb[i] + c;
        rs[i] = s % 10;
        c = s / 10;
    }
    if (c) rs[len++] = c;
    for (int i = 0; i < len; i++) out[i] = rs[len - 1 - i];
    return len;
}

static void run(const int *a, int n, const int *b, int m) {
    struct ListNode *l1 = list_from(a, n), *l2 = list_from(b, m);
    struct ListNode *r = addTwoNumbers(l1, l2);

    int got[102], want[102];
    int len = list_to(r, got, 102);
    CHECK(len == model(a, n, b, m, want) && same(got, want, len));

    /* inputs must be left untouched */
    int back[100];
    CHECK(list_to(l1, back, 100) == n && same(back, a, n));
    CHECK(list_to(l2, back, 100) == m && same(back, b, m));
    list_free(l1);
    list_free(l2);
    list_free(r);
}

/* a number with `len` digits and no leading zero (unless it is 0) */
static void number(int *d, int len) {
    for (int i = 0; i < len; i++) d[i] = (int)rng_range(i == 0 && len > 1, 9);
}

int main(void) {
    int out[102];
    lc_case = "example 1";
    run((int[]){7, 2, 4, 3}, 4, (int[]){5, 6, 4}, 3);
    CHECK(model((int[]){7, 2, 4, 3}, 4, (int[]){5, 6, 4}, 3, out) == 4 &&
          same(out, (int[]){7, 8, 0, 7}, 4));
    lc_case = "example 2"; run((int[]){2, 4, 3}, 3, (int[]){5, 6, 4}, 3);
    lc_case = "example 3"; run((int[]){0}, 1, (int[]){0}, 1);

    /* constraints: 1..100 nodes per list, digits 0..9, no leading zeros */
    int a[100], b[100];
    for (int i = 0; i < 100; i++) a[i] = b[i] = 9;
    lc_case = "100 nines + 100 nines (101-digit sum)"; run(a, 100, b, 100);
    lc_case = "100 nines + 1";                         run(a, 100, (int[]){1}, 1);
    lc_case = "1 + 100 nines";                         run((int[]){1}, 1, a, 100);

    int R = 5000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x445u + (uint64_t)r);
        int n = (int)rng_range(1, 100), m = (int)rng_range(1, 100);
        number(a, n);
        number(b, m);
        run(a, n, b, m);
    }
    report("0445 add-two-numbers-ii", 3, 3, R);
    return 0;
}
