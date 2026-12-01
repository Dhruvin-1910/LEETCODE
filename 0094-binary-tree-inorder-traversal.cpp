class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> result;
        stack<TreeNode*> pending;
        TreeNode* current = root;

        while (current != nullptr || !pending.empty()) {
            while (current != nullptr) {
                pending.push(current);
                current = current->left;
            }

            current = pending.top();
            pending.pop();
            result.push_back(current->val);
            current = current->right;
        }

        return result;
    }
};
