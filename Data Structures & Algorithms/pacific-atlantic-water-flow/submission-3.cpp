class Solution {
   public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int rows = heights.size(), cols = heights[0].size();
        vector<vector<bool>> pac(rows, vector<bool>(cols, false));
        vector<vector<bool>> atl(rows, vector<bool>(cols, false));
        constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        auto dfs = [&](this auto& self, int r, int c, vector<vector<bool>>& reachable,
                       int prev_height) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || reachable[r][c] == true ||
                heights[r][c] < prev_height) {
                return;
            }

            reachable[r][c] = true;
            for (const auto& [dr, dc] : dirs) {
                self(r + dr, c + dc, reachable, heights[r][c]);
            }
        };

        for (int c = 0; c < cols; ++c) {
            dfs(0, c, pac, heights[0][c]);                // 上边界 -> Pacific
            dfs(rows - 1, c, atl, heights[rows - 1][c]);  // 下边界 -> Atlantic
        }
        for (int r = 0; r < rows; ++r) {
            dfs(r, 0, pac, heights[r][0]);                // 左边界 -> Pacific
            dfs(r, cols - 1, atl, heights[r][cols - 1]);  // 右边界 -> Atlantic
        }

        vector<vector<int>> res;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (pac[r][c] && atl[r][c]) {
                    res.push_back({r, c});
                }
            }
        }
        return res;
    }
};
