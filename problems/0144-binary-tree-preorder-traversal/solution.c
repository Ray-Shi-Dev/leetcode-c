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
void preorder(struct TreeNode *node, int *ans, int *count) {
    if (node == NULL) {
        return;
    }
    ans[*count] = node->val;            // 寫自己（放最前面）
    *count = *count + 1;
    preorder(node->left, ans, count);   // 左
    preorder(node->right, ans, count);  // 右
}

int* preorderTraversal(struct TreeNode* root, int* returnSize) {
    int *ans = (int *)malloc(100 * sizeof(int));
    int count = 0;
    preorder(root, ans, &count);
    *returnSize = count;
    return ans;
}
// 檢查：[1,null,2,3] → [1,2,3]
