#include "traversal.h"
#include "solution.c"

int main(void) {
    return traversal_suite(inorderTraversal, IN, "0094 binary-tree-inorder-traversal",
                           (int[]){4, 2, 6, 5, 7, 1, 3, 9, 8});
}
