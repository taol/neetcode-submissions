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

class Codec {
private:
    void sericalizeDfs(TreeNode* root, string& res)
    {
        if(root == nullptr)
        {
            res += "N,";
            return;
        }
        res += to_string(root->val) + ",";
        sericalizeDfs(root->left, res);
        sericalizeDfs(root->right, res);
    }

    TreeNode* deserializeHelper(const string& data, int& pos)
    {
        // 🚀 优化 2：直接找下一个逗号的下标，消除 substr += 的碎片化拼装
        int commaPos = data.find(',', pos);
        int len = commaPos - pos; // 当前 token 的长度
        
        if (len == 1 && data[pos] == 'N') {
            pos = commaPos + 1; // 游标推过逗号
            return nullptr;
        }
        
        // C++ 的 stoi 直接支持截取子串转换
        int val = stoi(data.substr(pos, len));
        pos = commaPos + 1; // 游标推过逗号

        TreeNode* node = new TreeNode(val);
        node->left = deserializeHelper(data, pos);
        node->right = deserializeHelper(data, pos);
        return node;
    }
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string res;
        sericalizeDfs(root, res);
        return res;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        int pos = 0;
        return deserializeHelper(data, pos);
    }
};
