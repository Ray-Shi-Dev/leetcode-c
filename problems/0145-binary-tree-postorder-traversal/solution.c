/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
void postorder(struct TreeNode *node, int *ans, int *count) {
    if (node == NULL) {
        return;
    }
    postorder(node->left, ans, count);   // 左
    postorder(node->right, ans, count);  // 右
    ans[*count] = node->val;             // 寫自己（放最後面）
    *count = *count + 1;
}

int* postorderTraversal(struct TreeNode* root, int* returnSize) {
    int *ans = (int *)malloc(100 * sizeof(int));
    int count = 0;
    postorder(root, ans, &count);
    *returnSize = count;
    return ans;
}
// 檢查：[1,null,2,3] → [3,2,1]
