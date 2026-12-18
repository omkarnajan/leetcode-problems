/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
    int sumPath(TreeNode* root, int &sum){
        if(!root) return 0;

        int lsum = max(0, sumPath(root->left, sum));
        int rsum = max(0, sumPath(root->right, sum));

        // maxsum so far
        sum = max(sum, lsum + rsum + root->val);

        return max(lsum, rsum) + root->val;
        
    }
public:
    int maxPathSum(TreeNode* root) {
        int sum = INT_MIN;
        int ans = sumPath(root, sum);
        return sum;
    }
};