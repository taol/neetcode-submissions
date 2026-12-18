class DSU {
   private:
    vector<int> parent;
    vector<int> sz;

   public:
    DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        for (int i = 0; i <= n; ++i) {
            parent[i] = i;
        }
    }

    bool unite(int a, int b) {
        int ra = find(a);
        int rb = find(b);
        if (ra == rb) {
            return false;
        }

        if (sz[ra] < sz[rb]) {
            parent[ra] = rb;
            sz[rb] += sz[ra];
        } else {
            parent[rb] = ra;
            sz[ra] += sz[rb];
        }
        return true;
    }

    int find(int a) {
        if (parent[a] == a) {
            return a;
        }
        return parent[a] = find(parent[a]);
    }
};

class Solution {
   public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        DSU dsu(edges.size());
        for (const auto& e : edges) {
            if (!dsu.unite(e[0], e[1])) return e;
        }
        return {};
    }
};
