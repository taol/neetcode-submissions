class Solution {
   public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        int rows = grid.size(), cols = grid[0].size(), maxArea = 0, area = 0;
        constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        auto dfs = [&](this auto& self, int r, int c) -> int {
            if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == 0) {
                return 0;
            }
            grid[r][c] = 0;
            int current_area = 1;
            for (const auto& d : dirs) {
                current_area += self(r + d[0], c + d[1]);
            }
            return current_area;
        };

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                if (grid[i][j] == 1) {
                    maxArea = max(maxArea, dfs(i, j));
                }
            }
        }

        return maxArea;
    }
};
