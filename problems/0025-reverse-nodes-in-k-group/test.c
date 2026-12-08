#include "lc.h"
#include "solution.c"

/* The problem forbids changing values, so besides the value order this
   checks that node i of the output is the same node object the model
   says should be there. */
static struct ListNode *orig[5000];
static int want[5000]; /* want[i] = original position of the i-th output node */

static void run(const int *a, int n, int k) {
    struct ListNode *h = list_from(a, n);
    int i = 0;
    for (struct ListNode *p = h; p; p = p->next) orig[i++] = p;

    for (i = 0; i < n; i++) want[i] = i;
    for (int s = 0; s + k <= n; s += k)
        for (int l = s, r = s + k - 1; l < r; l++, r--) {
            int t = want[l];
            want[l] = want[r];
            want[r] = t;
        }

    struct ListNode *head = reverseKGroup(h, k), *p = head;
    for (i = 0; i < n; i++, p = p->next) {
        CHECK(p == orig[want[i]]);   /* same node object */
        CHECK(p->val == a[want[i]]); /* value untouched */
    }
    CHECK(p == NULL);
    list_free(head);
}

static void expect(const int *a, int n, int k, const int *out) {
    struct ListNode *r = reverseKGroup(list_from(a, n), k);
    int got[16];
    CHECK(list_to(r, got, 16) == n && same(got, out, n));
    list_free(r);
}

int main(void) {
    lc_case = "example 1"; expect((int[]){1, 2, 3, 4, 5}, 5, 2, (int[]){2, 1, 4, 3, 5});
    lc_case = "example 2"; expect((int[]){1, 2, 3, 4, 5}, 5, 3, (int[]){3, 2, 1, 4, 5});

    /* constraints: 1 <= k <= n <= 5000, 0 <= val <= 1000 */
    static int a[5000];
    for (int i = 0; i < 5000; i++) a[i] = i % 1001;
    lc_case = "n=1, k=1";       run(a, 1, 1);
    lc_case = "n=5000, k=1";    run(a, 5000, 1);
    lc_case = "n=5000, k=5000"; run(a, 5000, 5000);
    lc_case = "n=5000, k=4999"; run(a, 5000, 4999);

    int R = 3000;
    lc_case = "random";
    for (int r = 0; r < R; r++) {
        rng_seed(0x25u + (uint64_t)r);
        int n = (int)rng_range(1, r % 50 ? 60 : 5000);
        for (int i = 0; i < n; i++) a[i] = (int)rng_range(0, 1000);
        run(a, n, (int)rng_range(1, n));
    }
    report("0025 reverse-nodes-in-k-group", 2, 4, R);
    return 0;
}
