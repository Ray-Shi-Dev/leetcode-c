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
void inorder(struct TreeNode*node, int* ans,int* count){
    if(node == NULL){
        return;
    }
    inorder(node->left, ans, count);
    ans[*count]=node->val;
    *count=*count+1;
    inorder(node->right, ans, count);
}

int* inorderTraversal(struct TreeNode* root, int* returnSize) {
    int*ans=(int*)malloc(100 * sizeof(int));
    int count = 0;
    inorder(root, ans,&count);
    *returnSize = count;
    return ans;
}
