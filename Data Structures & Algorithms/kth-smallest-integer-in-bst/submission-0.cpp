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
    void kthSmallest(TreeNode* root, int k, int& counter, int& val)
    {
        if(root==nullptr)
        {
            return;
        }
        kthSmallest(root->left, k, counter, val);
        counter+=1;
        if(counter == k)
        {
            val = root->val;
            return; 
        }
        kthSmallest(root->right, k, counter, val);
    }
public:
    int kthSmallest(TreeNode* root, int k) {
        int val = -1, counter = 0;
        kthSmallest(root, k, counter, val);
        return val;
    }
};
