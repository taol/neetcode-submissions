class TrieNode {
   public:
    TrieNode* children[26] = {nullptr};
    bool isword = false;
};

class PrefixTree {
   private:
    TrieNode* root;

   public:
    PrefixTree() { root = new TrieNode(); }

    void insert(string word) {
        TrieNode* curr = root;
        for (auto& c : word) {
            int i = c - 'a';
            if (curr->children[i] == nullptr) {
                curr->children[i] = new TrieNode();
            }
            curr = curr->children[i];
        }

        curr->isword = true;
    }

    bool search(string word) {
        TrieNode* curr = root;
        for (auto& c : word) {
            int i = c - 'a';
            if (curr->children[i] == nullptr) {
                return false;
            }
            curr = curr->children[i];
        }
        return curr->isword == true;
    }

    bool startsWith(string prefix) {
        TrieNode* curr = root;
        for (auto& c : prefix) {
            int i = c - 'a';
            if (curr->children[i] == nullptr) {
                return false;
            }
            curr = curr->children[i];
        }
        return true;
    }
};
