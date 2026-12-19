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
    int idx = 0; 
    vector<int> pre; 
    unordered_map<int, int> indexesInPreOrder; 

    void build(TreeNode* &node, int s, int e) {
        if(s > e) return ;

        int v = pre[idx]; 
        idx++;
        int m = indexesInPreOrder[v];

        node = new TreeNode(v);
        
        build(node->left, s, m-1); 
        build(node->right, m+1, e);

        return;
    }

public:
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        TreeNode* root;
        for(int i = 0; i < inorder.size(); i++) {
            indexesInPreOrder[inorder[i]] = i;
        }

        pre = preorder; 

        build(root, 0,inorder.size()-1);
        return root;
    }
};