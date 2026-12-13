/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
   public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> visitedMap;

        auto dfs = [&](this auto& self, Node* curr) -> Node* {
            auto it = visitedMap.find(curr);
            if (it != visitedMap.end()) {
                return it->second;
            }
            Node* copy = new Node(curr->val);
            visitedMap[curr] = copy;
            copy->neighbors.reserve(curr->neighbors.size());
            for (auto neighbor : curr->neighbors) {
                copy->neighbors.push_back(self(neighbor));
            }
            return copy;
        };

        return dfs(node);
    }
};
