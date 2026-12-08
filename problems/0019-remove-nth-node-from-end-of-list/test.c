#include "lc.h"
#include "solution.c"

/* checks values and that every surviving node is one of the original nodes */
static void run(const int *a, int sz, int n) {
    struct ListNode *h = list_from(a, sz);
    struct ListNode *orig[30];
    int i = 0;
    for (struct ListNode *p = h; p; p = p->next) orig[i++] = p;

    struct ListNode *r = removeNthFromEnd(h, n);

    int got[30], want[30], k = 0;
    for (i = 0; i < sz; i++) if (i != sz - n) want[k++] = a[i];
    int len = list_to(r, got, 30);
    CHECK(len == sz - 1 && same(got, want, len));

    k = 0;
    for (struct ListNode *p = r; p; p = p->next, k++) {
        if (k == sz - n) k++; /* the removed position */
        CHECK(p == orig[k]);  /* no node was copied or reallocated */
    }
    list_free(r);
}

int main(void) {
    lc_case = "example 1"; run((int[]){1, 2, 3, 4, 5}, 5, 2);
    lc_case = "example 2"; run((int[]){1}, 1, 1);
    lc_case = "example 3"; run((int[]){1, 2}, 2, 1);

    /* constraints: 1 <= sz <= 30, 0 <= val <= 100, 1 <= n <= sz */
    int a[30];
    for (int i = 0; i < 30; i++) a[i] = i % 2 ? 100 : 0;
    lc_case = "sz=30, remove head"; run(a, 30, 30);
    lc_case = "sz=30, remove tail"; run(a, 30, 1);
    lc_case = "sz=2, remove head";  run(a, 2, 2);

    int R = 5000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x19u + (uint64_t)r);
        int sz = (int)rng_range(1, 30);
        for (int i = 0; i < sz; i++) a[i] = (int)rng_range(0, 100);
        run(a, sz, (int)rng_range(1, sz));
    }
    report("0019 remove-nth-node-from-end-of-list", 3, 3, R);
    return 0;
}
