class Solution {
   public:
    int numIslands(vector<vector<char>>& grid) {
        int counter = 0;
        static constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        const int rows = grid.size();
        const int cols = grid[0].size();

        auto dfs = [&grid, rows, cols](auto& self, int r, int c) {
            if (r < 0 || r >= rows || c < 0 || c >= cols || grid[r][c] == '0') {
                return;
            }

            grid[r][c] = '0';
            for (const auto& d : dirs) {
                self(self, r + d[0], c + d[1]);
            }
        };

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == '1') {
                    ++counter;
                    dfs(dfs, r, c);
                }
            }
        }
        return counter;
    }
};
