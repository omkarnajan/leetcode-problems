class Solution {
public:
    int dfs(TreeNode* root, unordered_map<long long, int>& umap, long long sum, int target) {
        int count = 0;

        sum += root->val;
        long long extra = sum - target;
        if (umap.find(extra) != umap.end()) {
            count += umap[extra];
        }

        int a = 0, b = 0;
        umap[sum]++;
        if (root->left) {
            a = dfs(root->left, umap, sum, target);
        }
        if (root->right) {
            b = dfs(root->right, umap, sum, target);
        }
        umap[sum]--;
        return a + b + count;
    }

    int pathSum(TreeNode* root, int targetSum) {
        if (root == NULL) {
            return 0;
        }
        unordered_map<long long, int> umap;
        umap[0] = 1;

        return dfs(root, umap, 0, targetSum);
    }
};