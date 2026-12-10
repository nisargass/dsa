/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

int max(int a, int b) {
    return a > b ? a : b;
}

int* solve(struct TreeNode* root) {

    int* ans = malloc(2 * sizeof(int));

    if (root == NULL) {
        ans[0] = 0;
        ans[1] = 0;
        return ans;
    }

    int* left = solve(root->left);
    int* right = solve(root->right);

    
    ans[0] = root->val + left[1] + right[1];

   
    ans[1] = max(left[0], left[1])
           + max(right[0], right[1]);

    free(left);
    free(right);

    return ans;
}

int rob(struct TreeNode* root) {

    int* ans = solve(root);

    int result = max(ans[0], ans[1]);

    free(ans);

    return result;
}