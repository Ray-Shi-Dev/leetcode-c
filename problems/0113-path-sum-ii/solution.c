/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int path[5000];
int pathLen = 0;
int** res;
int* colSizes;
int resCount = 0;

void dfs(struct TreeNode* root, int remain){
    if(root == NULL){
        return;
    }
    path[pathLen] = root->val;
    pathLen = pathLen + 1;
    remain = remain - root->val;
    if(root->left == NULL && root->right == NULL && remain == 0){
        res[resCount] = (int*)malloc(pathLen * sizeof(int));
        for(int i = 0; i < pathLen; i++){
            res[resCount][i] = path[i];
        }
        colSizes[resCount] = pathLen;
        resCount = resCount + 1;
    }
    dfs(root->left, remain);
    dfs(root->right, remain);
    pathLen = pathLen - 1;
}

int** pathSum(struct TreeNode* root, int targetSum, int* returnSize, int** returnColumnSizes) {
    res = (int**)malloc(5000 * sizeof(int*));
    colSizes = (int*)malloc(5000 * sizeof(int));
    resCount = 0;
    pathLen = 0;
    dfs(root, targetSum);
    *returnSize = resCount;
    *returnColumnSizes = colSizes;
    return res;
}
