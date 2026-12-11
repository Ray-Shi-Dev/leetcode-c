/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
void inorder(struct TreeNode* root, int* nums, int* count){
    if(root == NULL){
        return;
    }
    inorder(root->left, nums, count);
    nums[*count] = root->val;
    *count = *count + 1;
    inorder(root->right, nums, count);
}

struct TreeNode* build(int* nums, int left, int right){
    if(left > right){
        return NULL;
    }
    int mid = left + (right - left) / 2;
    struct TreeNode* root = (struct TreeNode*)malloc(sizeof(struct TreeNode));
    root->val = nums[mid];
    root->left = build(nums, left, mid - 1);
    root->right = build(nums, mid + 1, right);
    return root;
}

struct TreeNode* balanceBST(struct TreeNode* root) {
    int* nums = (int*)malloc(10000 * sizeof(int));
    int count = 0;
    inorder(root, nums, &count);
    struct TreeNode* ans = build(nums, 0, count - 1);
    free(nums);
    return ans;
}
