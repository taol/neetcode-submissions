class Solution {
   private:
    static constexpr int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    void dfs(vector<vector<char>>& grid, int r, int c) {
        if (r < 0 || r >= grid.size() || c < 0 || c >= grid[0].size() || grid[r][c] == '0') {
            return;
        }

        grid[r][c] = '0';
        for (const auto& d : dirs) {
            dfs(grid, r + d[0], c + d[1]);
        }
    }

   public:
    int numIslands(vector<vector<char>>& grid) {
        int counter = 0;
        for(int r=0; r<grid.size(); ++r)
        {
            for(int c=0; c<grid[0].size(); ++c)
            {
                if(grid[r][c] == '1')
                {
                    ++counter;
                    dfs(grid, r, c);
                }
            }
        }
        return counter;
    }
};
