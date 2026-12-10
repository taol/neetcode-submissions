class Solution {
   public:
    int orangesRotting(vector<vector<int>>& grid) {
        queue<pair<int, int>> frontiers;
        int rows = grid.size(), cols = grid[0].size();
        int fresh_count = 0;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 2) {
                    frontiers.push({r, c});
                }
                else if (grid[r][c] == 1) {
                    fresh_count++; // 记住世界上还有多少好橘子
                }
            }
        }

        if (fresh_count == 0) return 0;
        
        constexpr int dirs[4][2] = {{1, 0},{-1, 0},{0, 1},{0, -1}};
        int maxDepth = 0;
        while(!frontiers.empty() && fresh_count > 0)
        {
            int len = frontiers.size();
            ++maxDepth;
            for(int i=0; i<len; ++i)
            {
                auto pos = frontiers.front();
                grid[pos.first][pos.second] = -1;
                frontiers.pop();
                for(auto& d : dirs)
                {
                    int nr = pos.first + d[0];
                    int nc = pos.second + d[1];
                    if(nr>=0 && nr<rows && nc >=0 && nc<cols && grid[nr][nc] == 1)
                    {
                        grid[nr][nc] = 2;
                        frontiers.push({nr, nc});
                        fresh_count--; // 实时扣除好橘子库存
                    }
                }
            }
        }

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (grid[r][c] == 1) {
                    return -1;
                }
            }
        }
        return fresh_count == 0 ? maxDepth : -1;;
    }
};
