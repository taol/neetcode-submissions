class Solution {
   public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size(), maxArea = 0, area = 0;
        constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        auto dfs =
            [&](this auto& self, int r, int c, int& area) {
                if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == 0) {
                    return;
                }
                grid[r][c] = 0;
                ++area;
                for (auto d : dirs) {
                    self(r + d[0], c + d[1], area);
                }
            };

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (grid[i][j] == 1) {
                    dfs(i, j, area);
                    maxArea = max(maxArea, area);
                    area = 0;
                }
            }
        }

        return maxArea;
    }
};
