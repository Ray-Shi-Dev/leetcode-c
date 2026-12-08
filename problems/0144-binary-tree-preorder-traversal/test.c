#include "traversal.h"
#include "solution.c"

int main(void) {
    return traversal_suite(preorderTraversal, PRE, "0144 binary-tree-preorder-traversal",
                           (int[]){1, 2, 4, 5, 6, 7, 3, 8, 9});
}
