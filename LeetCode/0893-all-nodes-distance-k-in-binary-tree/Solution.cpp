class Solution {
public:
    vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
        unordered_map<TreeNode*, TreeNode*> parent;
        
        function<void(TreeNode*, TreeNode*)> build = [&](TreeNode* node, TreeNode* par) {
            if (!node) return;
            parent[node] = par;
            build(node->left, node);
            build(node->right, node);
        };
        
        build(root, nullptr);
        
        queue<TreeNode*> q;
        q.push(target);
        unordered_set<TreeNode*> vis{target};
        int distance = 0;
        
        while (!q.empty() && distance < k) {
            int sz = q.size();
            while (sz--) {
                TreeNode* temp = q.front();
                q.pop();
                for (TreeNode* nb : {temp->left, temp->right, parent[temp]}) {
                    if (nb && !vis.count(nb)) {
                        vis.insert(nb);
                        q.push(nb);
                    }
                }
            }
            distance++;
        }
        
        vector<int> result;
        while (!q.empty()) {
            result.push_back(q.front()->val);
            q.pop();
        }
        return result;
    }
};