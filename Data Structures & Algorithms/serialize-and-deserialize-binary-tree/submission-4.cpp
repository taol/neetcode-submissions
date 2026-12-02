/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:
    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string output;
        serializeHelper(output, root);
        return output;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {
        stringstream ss(data);
        return deserializeHelper(ss);
    }

private:
    TreeNode* deserializeHelper(stringstream& ss) {
        string value;
        if (!getline(ss, value, ',')) { // 直接从 stream 读取
            return nullptr;
        }

        if (value == "#") {
            return nullptr;
        }

        TreeNode* node = new TreeNode(stoi(value));
        node->left = deserializeHelper(ss); // ss 内部维护位置
        node->right = deserializeHelper(ss);
        return node;
    }

    void serializeHelper(string& output, TreeNode* root) {
        if (root == nullptr) {
            output += "#,";
            return;
        }

        output += (to_string(root->val) + ",");
        serializeHelper(output, root->left);
        serializeHelper(output, root->right);
    }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));