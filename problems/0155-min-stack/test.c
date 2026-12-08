#include "lc.h"
#include "solution.c"

/* reference: plain array, getMin by linear scan */
static int ref[30000], top;

static int ref_min(void) {
    int m = ref[0];
    for (int i = 1; i < top; i++) if (ref[i] < m) m = ref[i];
    return m;
}

int main(void) {
    lc_case = "example 1";
    MinStack *s = minStackCreate();
    minStackPush(s, -2);
    minStackPush(s, 0);
    minStackPush(s, -3);
    CHECK(minStackGetMin(s) == -3);
    minStackPop(s);
    CHECK(minStackTop(s) == 0);
    CHECK(minStackGetMin(s) == -2);
    minStackFree(s);

    /* duplicate minimums: popping one copy must keep the other */
    lc_case = "duplicate min";
    s = minStackCreate();
    minStackPush(s, 1);
    minStackPush(s, 1);
    minStackPop(s);
    CHECK(minStackGetMin(s) == 1);
    minStackFree(s);

    /* constraints: values span the full int range, at most 3e4 calls,
       pop/top/getMin only on a non-empty stack */
    lc_case = "3e4 pushes, descending from INT_MAX";
    s = minStackCreate();
    for (int i = 0; i < 30000; i++) minStackPush(s, INT32_MAX - i);
    CHECK(minStackGetMin(s) == INT32_MAX - 29999);
    minStackFree(s);

    lc_case = "INT_MIN then INT_MAX";
    s = minStackCreate();
    minStackPush(s, INT32_MIN);
    minStackPush(s, INT32_MAX);
    CHECK(minStackGetMin(s) == INT32_MIN && minStackTop(s) == INT32_MAX);
    minStackFree(s);

    int R = 2000;
    lc_case = "random op sequence";
    for (int r = 0; r < R; r++) {
        rng_seed(0x155u + (uint64_t)r);
        s = minStackCreate();
        top = 0;
        int ops = (int)rng_range(1, r % 100 ? 200 : 30000);
        int span = r % 3 ? 5 : INT32_MAX; /* small spans force duplicates */
        for (int o = 0; o < ops; o++) {
            int op = top == 0 ? 0 : (int)rng_range(0, 3);
            if (op == 0) {
                int v = (int)rng_range(-(long long)span - (span == INT32_MAX), span);
                minStackPush(s, v);
                ref[top++] = v;
            } else if (op == 1) {
                minStackPop(s);
                top--;
            } else if (op == 2) {
                CHECK(minStackTop(s) == ref[top - 1]);
            } else {
                CHECK(minStackGetMin(s) == ref_min());
            }
        }
        minStackFree(s);
    }
    report("0155 min-stack", 1, 3, R);
    return 0;
}
