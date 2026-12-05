class TrieNode {
   public:
    TrieNode* child[26] = {nullptr};
    bool isword = false;
};
class WordDictionary {
   private:
    TrieNode* root;

    bool search(string& word, int i, TrieNode* curr) {
        if (i == word.size()) {
            return curr->isword;
        }
        if (word[i] != '.') {
            int idx = word[i] - 'a';
            if (curr->child[idx] == nullptr) {
                return false;
            }
            curr = curr->child[idx];
            return search(word, i + 1, curr);
        } else if (word[i] == '.') {
            for (int k = 0; k < 26; ++k) {
                if (curr->child[k] != nullptr) {
                    if (search(word, i + 1, curr->child[k])) {
                        return true;
                    }
                }
            }
        }
        //return false;
    }

   public:
    WordDictionary() { root = new TrieNode(); }

    void addWord(string word) {
        TrieNode* curr = root;
        for (auto& c : word) {
            int i = c - 'a';
            if (curr->child[i] == nullptr) {
                curr->child[i] = new TrieNode();
            }
            curr = curr->child[i];
        }

        curr->isword = true;
    }

    bool search(string word) { return search(word, 0, root); }
};
