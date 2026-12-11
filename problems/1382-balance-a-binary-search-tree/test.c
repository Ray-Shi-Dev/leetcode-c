#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "lc.h"
#include "solution.c"

/* Checks are on properties, since many balanced BSTs are correct:
   same values in sorted order, every node balanced, input left untouched. */

static int to_inorder(const struct TreeNode *t, int *out, int n) {
    if (!t) return n;
    n = to_inorder(t->left, out, n);
    out[n++] = t->val;
    return to_inorder(t->right, out, n);
}

static int to_preorder(const struct TreeNode *t, int *out, int n) {
    if (!t) { out[n++] = -1; return n; } /* values are >= 1, so -1 marks null */
    out[n++] = t->val;
    n = to_preorder(t->left, out, n);
    return to_preorder(t->right, out, n);
}

static int balanced_height(const struct TreeNode *t) { /* -1 if unbalanced */
    if (!t) return 0;
    int a = balanced_height(t->left), b = balanced_height(t->right);
    if (a < 0 || b < 0 || a - b > 1 || b - a > 1) return -1;
    return 1 + (a > b ? a : b);
}

static int before[20001], after[20001], vin[10000], vout[10000];

static void run(struct TreeNode *t) {
    int pre = to_preorder(t, before, 0);
    int n = to_inorder(t, vin, 0);
    struct TreeNode *b = balanceBST(t);
    CHECK(to_preorder(t, after, 0) == pre && same(before, after, pre)); /* input untouched */
    CHECK(to_inorder(b, vout, 0) == n && same(vin, vout, n));          /* same sorted values */
    CHECK(balanced_height(b) >= 0);
    tree_free(b);
    tree_free(t);
}

/* BST by inserting distinct values in random order (iterative, so deep shapes are fine) */
static struct TreeNode *random_bst(int n) {
    int *v = malloc((size_t)n * sizeof *v);
    for (int i = 0; i < n; i++) v[i] = i + 1;
    for (int i = n - 1; i > 0; i--) {
        int j = (int)rng_range(0, i), x = v[i];
        v[i] = v[j]; v[j] = x;
    }
    struct TreeNode *root = NULL;
    for (int i = 0; i < n; i++) {
        struct TreeNode *z = calloc(1, sizeof *z), **p = &root;
        z->val = v[i] * 7 + (int)rng_range(0, 6); /* distinct, within 1..10^5 */
        while (*p) p = z->val < (*p)->val ? &(*p)->left : &(*p)->right;
        *p = z;
    }
    free(v);
    return root;
}

int main(void) {
    lc_case = "example [1,null,2,null,3,null,4,null,null]";
    run(tree_from_level((int[]){1, NUL, 2, NUL, 3, NUL, 4}, 7));
    lc_case = "example [2,1,3]";
    run(tree_from_level((int[]){2, 1, 3}, 3));

    /* constraints: 1..10^4 nodes, values 1..10^5 */
    lc_case = "single node";             run(tree_chain(1, true));
    lc_case = "10^4-node right chain";   run(tree_chain(10000, false));
    struct TreeNode *lc = tree_chain(10000, true);   /* values 1..n going down-left; */
    for (struct TreeNode *t = lc; t; t = t->left)    /* flip them so it is a BST   */
        t->val = 10001 - t->val;
    lc_case = "10^4-node left chain";    run(lc);

    int R = 3000;
    lc_case = "random BST";
    for (int r = 0; r < R; r++) {
        rng_seed(0x1382u + (uint64_t)r);
        run(random_bst((int)rng_range(1, r % 10 ? 200 : 10000)));
    }
    report("1382 balance-a-binary-search-tree", 2, 3, R);
    return 0;
}
