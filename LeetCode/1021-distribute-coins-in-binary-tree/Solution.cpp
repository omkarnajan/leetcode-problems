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
    int moves = 0;

    int dfs(TreeNode* node) {
        if (!node) return 0;

        // Get excess coins (positive) or deficit (negative) from subtrees
        int leftExcess = dfs(node->left);
        int rightExcess = dfs(node->right);

        // Moves needed between this node and its children
        moves += abs(leftExcess) + abs(rightExcess);

        // Return net excess coins for this subtree (keeping 1 for the current node)
        return node->val + leftExcess + rightExcess - 1;
    }

public:
    int distributeCoins(TreeNode* root) {
        dfs(root);
        return moves;
    }
};