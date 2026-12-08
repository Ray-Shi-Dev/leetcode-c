#include "traversal.h"
#include "solution.c"

int main(void) {
    return traversal_suite(postorderTraversal, POST, "0145 binary-tree-postorder-traversal",
                           (int[]){4, 6, 7, 5, 2, 9, 8, 3, 1});
}
