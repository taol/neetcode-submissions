class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (!dict.contains(endWord)) return 0;

        queue<string> q;
        q.push(beginWord);
        dict.erase(beginWord);

        int steps = 1;
        while (!q.empty()) {
            int len = q.size();
            for (int i = 0; i < len; ++i) {
                string word = std::move(q.front());
                q.pop();

                for (char& ch : word) {
                    char orig = ch;
                    for (char c = 'a'; c <= 'z'; ++c) {
                        if (c == orig) continue;
                        ch = c;
                        if (dict.contains(word)) {
                            if (word == endWord) return steps + 1;
                            dict.erase(word); // 入队即标记, 省去 visited 表
                            q.push(word);
                        }
                    }
                    ch = orig; // 还原当前位, 继续试下一位
                }
            }
            ++steps;
        }
        return 0;
    }
};