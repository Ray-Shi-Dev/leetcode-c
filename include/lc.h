/* Types and helpers that LeetCode's C judge provides implicitly,
 * plus the small toolkit every test uses. */
#ifndef LC_H
#define LC_H

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* ---------- failure reporting ---------- */

static const char *lc_case = "";   /* label of the case being run */
static uint64_t lc_seed;           /* seed of the current random case */

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) {                                                    \
            fprintf(stderr, "FAIL %s:%d  %s  [case %s, seed %llu]\n",     \
                    __FILE__, __LINE__, #cond, lc_case,                   \
                    (unsigned long long)lc_seed);                         \
            exit(1);                                                      \
        }                                                                 \
    } while (0)

/* ---------- deterministic PRNG (splitmix64) ---------- */

static uint64_t lc_state;

static inline void rng_seed(uint64_t s) { lc_seed = s; lc_state = s; }

static inline uint64_t rng_next(void) {
    uint64_t z = (lc_state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}

/* uniform integer in [lo, hi] */
static inline long long rng_range(long long lo, long long hi) {
    return lo + (long long)(rng_next() % (uint64_t)(hi - lo + 1));
}

/* ---------- linked lists ---------- */

static inline struct ListNode *list_from(const int *a, int n) {
    struct ListNode dummy = {0, NULL}, *t = &dummy;
    for (int i = 0; i < n; i++) {
        t->next = malloc(sizeof *t->next);
        t = t->next;
        t->val = a[i];
        t->next = NULL;
    }
    return dummy.next;
}

/* copies up to cap values into out, returns the list length */
static inline int list_to(const struct ListNode *h, int *out, int cap) {
    int n = 0;
    for (; h; h = h->next, n++) {
        CHECK(n < cap); /* also catches cycles */
        out[n] = h->val;
    }
    return n;
}

static inline void list_free(struct ListNode *h) {
    while (h) {
        struct ListNode *nx = h->next;
        free(h);
        h = nx;
    }
}

static inline bool same(const int *a, const int *b, int n) {
    return n == 0 || memcmp(a, b, (size_t)n * sizeof *a) == 0;
}

/* ---------- binary trees ---------- */

#define NUL INT32_MIN /* "null" marker for level-order arrays */

/* LeetCode level-order encoding, e.g. {1, NUL, 2, 3} */
static inline struct TreeNode *tree_from_level(const int *a, int n) {
    if (n == 0 || a[0] == NUL) return NULL;
    struct TreeNode **q = malloc((size_t)n * sizeof *q);
    int head = 0, tail = 0, i = 1;
    struct TreeNode *root = calloc(1, sizeof *root);
    root->val = a[0];
    q[tail++] = root;
    while (i < n && head < tail) {
        struct TreeNode *cur = q[head++];
        for (int side = 0; side < 2 && i < n; side++, i++) {
            if (a[i] == NUL) continue;
            struct TreeNode *c = calloc(1, sizeof *c);
            c->val = a[i];
            if (side == 0) cur->left = c; else cur->right = c;
            q[tail++] = c;
        }
    }
    free(q);
    return root;
}

/* random tree with n nodes: each new node hangs off a random free slot */
static inline struct TreeNode *tree_random(int n, int lo, int hi) {
    if (n == 0) return NULL;
    struct TreeNode **nodes = malloc((size_t)n * sizeof *nodes);
    for (int i = 0; i < n; i++) {
        nodes[i] = calloc(1, sizeof **nodes);
        nodes[i]->val = (int)rng_range(lo, hi);
    }
    for (int i = 1; i < n; i++) {
        for (;;) {
            struct TreeNode *p = nodes[rng_range(0, i - 1)];
            struct TreeNode **slot = rng_next() & 1 ? &p->left : &p->right;
            if (!*slot) { *slot = nodes[i]; break; }
        }
    }
    struct TreeNode *root = nodes[0];
    free(nodes);
    return root;
}

/* a path of n nodes, all left children or all right children */
static inline struct TreeNode *tree_chain(int n, bool left) {
    struct TreeNode *root = NULL;
    for (int i = n; i >= 1; i--) {
        struct TreeNode *t = calloc(1, sizeof *t);
        t->val = i;
        if (left) t->left = root; else t->right = root;
        root = t;
    }
    return root;
}

static inline void tree_free(struct TreeNode *t) {
    if (!t) return;
    tree_free(t->left);
    tree_free(t->right);
    free(t);
}

/* ---------- summary line ---------- */

static inline void report(const char *name, int examples, int boundary, int random) {
    printf("%-38s examples %2d  boundary %2d  random %6d  ok\n",
           name, examples, boundary, random);
}

#endif
