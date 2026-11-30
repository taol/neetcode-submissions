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
private:
    void goodNodes(TreeNode* root, int& pathMax, int& counter)
    {
        if(root == nullptr)
        {
            return;
        }
        pathMax = max(pathMax, root->val);
        if(root->val >= pathMax)
        {
            ++counter;
        }
        goodNodes(root->left, pathMax, counter);
        goodNodes(root->right, pathMax, counter);
    }
public:
    int goodNodes(TreeNode* root) {
        int pathMax = INT_MIN;
        int counter = 0;
        goodNodes(root, pathMax, counter);
        return counter;
    }
};
