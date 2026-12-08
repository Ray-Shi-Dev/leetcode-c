/* Shared driver for 0094 / 0144 / 0145. The reference walks the tree
   iteratively with an explicit stack, so it shares no code path with the
   recursive solutions under test. */
#ifndef TRAVERSAL_H
#define TRAVERSAL_H

#include "lc.h"

enum order { PRE, IN, POST };

static inline int model(struct TreeNode *root, enum order o, int *out) {
    struct TreeNode *st[200];
    int top = 0, n = 0;
    struct TreeNode *cur = root, *last = NULL;
    while (cur || top) {
        if (cur) {
            if (o == PRE) out[n++] = cur->val;
            st[top++] = cur;
            cur = cur->left;
            continue;
        }
        struct TreeNode *t = st[top - 1];
        if (o == POST && t->right && t->right != last) {
            cur = t->right;
            continue;
        }
        top--;
        if (o == IN) out[n++] = t->val;
        if (o == POST) { out[n++] = t->val; last = t; }
        else cur = t->right;
    }
    return n;
}

typedef int *(*traversal_fn)(struct TreeNode *, int *);

static inline void run_tree(traversal_fn f, enum order o, struct TreeNode *t) {
    int want[100], len = -1;
    int n = model(t, o, want);
    int *got = f(t, &len);
    CHECK(len == n && same(got, want, n));
    free(got);
    tree_free(t);
}

static inline void run_level(traversal_fn f, enum order o, const int *lv, int n,
                      const int *out, int m) {
    int len = -1;
    struct TreeNode *t = tree_from_level(lv, n);
    int *got = f(t, &len);
    CHECK(len == m && same(got, out, m));
    free(got);
    run_tree(f, o, t); /* the reference must agree on the examples too */
}

static inline int traversal_suite(traversal_fn f, enum order o, const char *name,
                           const int ex2[9]) {
    lc_case = "example [1,null,2,3]";
    static const int out1[3][3] = {{1, 2, 3}, {1, 3, 2}, {3, 2, 1}};
    run_level(f, o, (int[]){1, NUL, 2, 3}, 4,
              out1[o == PRE ? 0 : o == IN ? 1 : 2], 3);

    lc_case = "example [1,2,3,4,5,null,8,null,null,6,7,9]";
    run_level(f, o, (int[]){1, 2, 3, 4, 5, NUL, 8, NUL, NUL, 6, 7, 9}, 12, ex2, 9);

    lc_case = "example []";  run_level(f, o, NULL, 0, NULL, 0);
    lc_case = "example [1]"; run_level(f, o, (int[]){1}, 1, (int[]){1}, 1);

    /* constraints: 0..100 nodes, -100 <= val <= 100 */
    lc_case = "100-node left chain";  run_tree(f, o, tree_chain(100, true));
    lc_case = "100-node right chain"; run_tree(f, o, tree_chain(100, false));

    int R = 5000;
    lc_case = "random shape";
    for (int r = 0; r < R; r++) {
        rng_seed(0x94u * (o + 1) + (uint64_t)r);
        run_tree(f, o, tree_random((int)rng_range(0, 100), -100, 100));
    }
    report(name, 4, 2, R);
    return 0;
}

#endif
