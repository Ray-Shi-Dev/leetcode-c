/* LeetCode's template leaves some parameters unused; that is not the code under test. */
#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "lc.h"
#include "solution.c"

/* Reference: one post-order pass that returns -1 as soon as a subtree is
   unbalanced, instead of recomputing heights from every node. */
static int ref_height(const struct TreeNode *t) {
    if (!t) return 0;
    int a = ref_height(t->left);
    if (a < 0) return -1;
    int b = ref_height(t->right);
    if (b < 0) return -1;
    if (a - b > 1 || b - a > 1) return -1;
    return 1 + (a > b ? a : b);
}

static int seen[2];

static void run(struct TreeNode *t, int want) { /* want: 0, 1, or -1 = use reference */
    bool ref = ref_height(t) >= 0;
    bool got = isBalanced(t);
    CHECK(got == ref);
    if (want >= 0) CHECK(got == (bool)want);
    seen[got]++;
    tree_free(t);
}

/* random tree of n nodes whose shape is close to balanced, so both answers occur */
static struct TreeNode *near_balanced(int n) {
    if (n == 0) return NULL;
    int l = (n - 1) / 2;
    if (rng_range(0, 19) == 0) l += (int)rng_range(-2, 2); /* occasional skew */
    if (l < 0) l = 0;
    if (l > n - 1) l = n - 1;
    struct TreeNode *t = calloc(1, sizeof *t);
    t->val = (int)rng_range(-10000, 10000);
    t->left = near_balanced(l);
    t->right = near_balanced(n - 1 - l);
    return t;
}

static struct TreeNode *complete(int n) {
    int *a = malloc((size_t)n * sizeof *a);
    for (int i = 0; i < n; i++) a[i] = i;
    struct TreeNode *t = tree_from_level(a, n);
    free(a);
    return t;
}

int main(void) {
    lc_case = "example [3,9,20,null,null,15,7]";
    run(tree_from_level((int[]){3, 9, 20, NUL, NUL, 15, 7}, 7), 1);
    lc_case = "example [1,2,2,3,3,null,null,4,4]";
    run(tree_from_level((int[]){1, 2, 2, 3, 3, NUL, NUL, 4, 4}, 9), 0);
    lc_case = "example []";
    run(NULL, 1);

    /* constraints: 0..5000 nodes */
    lc_case = "2-node chain";          run(tree_chain(2, true), 1);
    lc_case = "3-node chain";          run(tree_chain(3, false), 0);
    lc_case = "5000-node left chain";  run(tree_chain(5000, true), 0);
    lc_case = "5000-node right chain"; run(tree_chain(5000, false), 0);
    lc_case = "complete tree, 5000";   run(complete(5000), 1);
    lc_case = "complete tree, 4095";   run(complete(4095), 1);

    int R = 6000;
    for (int r = 0; r < R; r++) {
        rng_seed(0x110u + (uint64_t)r);
        if (r % 2) {
            lc_case = "random shape";
            run(tree_random((int)rng_range(0, 40), -10000, 10000), -1);
        } else {
            lc_case = "near-balanced shape";
            run(near_balanced((int)rng_range(0, 200)), -1);
        }
    }
    CHECK(seen[0] > 1000 && seen[1] > 1000); /* both answers are exercised */
    report("0110 balanced-binary-tree", 3, 6, R);
    return 0;
}
