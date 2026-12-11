#pragma GCC diagnostic ignored "-Wunused-parameter"
#include "lc.h"
#include "solution.c"

/* A path list in canonical order, so answers in any order compare equal. */
typedef struct { int *v; int n; } Path;

static int cmp_path(const void *x, const void *y) {
    const Path *a = x, *b = y;
    int m = a->n < b->n ? a->n : b->n;
    for (int i = 0; i < m; i++)
        if (a->v[i] != b->v[i]) return a->v[i] < b->v[i] ? -1 : 1;
    return (a->n > b->n) - (a->n < b->n);
}

/* Reference: iterative DFS with an explicit stack; the prefix sum and the
   path are indexed by depth, so no global state and no backtracking step. */
static int reference(struct TreeNode *root, int target, Path *out) {
    if (!root) return 0;
    struct TreeNode **st = malloc(5000 * sizeof *st);
    int *dep = malloc(5000 * sizeof *dep), *val = malloc(5000 * sizeof *val);
    long *sum = malloc(5000 * sizeof *sum);
    int top = 0, cnt = 0;
    st[top] = root; dep[top++] = 0;
    while (top) {
        struct TreeNode *t = st[--top];
        int d = dep[top];
        val[d] = t->val;
        sum[d] = (d ? sum[d - 1] : 0) + t->val;
        if (!t->left && !t->right) {
            if (sum[d] == target) {
                out[cnt].n = d + 1;
                out[cnt].v = malloc((size_t)(d + 1) * sizeof(int));
                memcpy(out[cnt].v, val, (size_t)(d + 1) * sizeof(int));
                cnt++;
            }
            continue;
        }
        if (t->right) { st[top] = t->right; dep[top++] = d + 1; }
        if (t->left)  { st[top] = t->left;  dep[top++] = d + 1; }
    }
    free(st); free(dep); free(val); free(sum);
    return cnt;
}

static Path want[5000], got[5000];

static int run(struct TreeNode *t, int target) {
    int n = reference(t, target, want);
    int size = -1, *cols = NULL;
    int **res_ = pathSum(t, target, &size, &cols);
    CHECK(size == n);
    for (int i = 0; i < size; i++) { got[i].v = res_[i]; got[i].n = cols[i]; }
    qsort(want, (size_t)n, sizeof want[0], cmp_path);
    qsort(got, (size_t)size, sizeof got[0], cmp_path);
    for (int i = 0; i < n; i++) {
        CHECK(got[i].n == want[i].n && same(got[i].v, want[i].v, want[i].n));
        free(want[i].v);
    }
    for (int i = 0; i < size; i++) free(res_[i]);
    free(res_);
    free(cols);
    tree_free(t);
    return n;
}

static void set_all(struct TreeNode *t, int v) {
    if (!t) return;
    t->val = v; set_all(t->left, v); set_all(t->right, v);
}

int main(void) {
    lc_case = "example 1";
    CHECK(run(tree_from_level((int[]){5, 4, 8, 11, NUL, 13, 4, 7, 2, NUL, NUL, 5, 1}, 13), 22) == 2);
    lc_case = "example 2";
    CHECK(run(tree_from_level((int[]){1, 2, 3}, 3), 5) == 0);
    lc_case = "example 3";
    CHECK(run(tree_from_level((int[]){1, 2}, 2), 0) == 0);

    /* constraints: 0..5000 nodes, -1000 <= val, targetSum <= 1000 */
    lc_case = "empty tree"; CHECK(run(NULL, 0) == 0);
    struct TreeNode *c = tree_chain(5000, true);
    set_all(c, 0);
    lc_case = "5000-node chain of zeros, one 5000-long path"; CHECK(run(c, 0) == 1);
    int *a = malloc(4095 * sizeof *a);
    for (int i = 0; i < 4095; i++) a[i] = 0;
    lc_case = "complete tree of zeros, every leaf matches";
    CHECK(run(tree_from_level(a, 4095), 0) == 2048);
    a[0] = -1000;
    lc_case = "complete tree, root -1000"; CHECK(run(tree_from_level(a, 4095), -1000) == 2048);
    free(a);

    int R = 6000, hits = 0;
    lc_case = "random shape, small values";
    for (int r = 0; r < R; r++) {
        rng_seed(0x113u + (uint64_t)r);
        int n = (int)rng_range(0, 60);
        hits += run(tree_random(n, -5, 5), (int)rng_range(-10, 10)) > 0;
    }
    CHECK(hits > R / 10); /* enough cases actually have matching paths */
    report("0113 path-sum-ii", 3, 4, R);
    return 0;
}
