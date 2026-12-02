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
    int maxSumViaNode(TreeNode* root, int& maxSum) {
        if (root == nullptr) {
            return 0;
        }
        int leftSum = maxSumViaNode(root->left, maxSum);
        int rightSum = maxSumViaNode(root->right, maxSum);
        int maxSumViaNode = ranges::max({leftSum + root->val, rightSum + root->val, root->val});
        maxSum = ranges::max({maxSum, maxSumViaNode, leftSum + rightSum + root->val});
        return maxSumViaNode;
    }

   public:
    int maxPathSum(TreeNode* root) {
        int maxSum = INT_MIN;
        maxSumViaNode(root, maxSum);
        return maxSum;
    }
};
