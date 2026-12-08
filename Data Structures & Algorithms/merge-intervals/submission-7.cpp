class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        if (intervals.empty()) return {};
        
        sort(intervals.begin(), intervals.end());
        vector<vector<int>> merged;
        
        // 彻底抛弃临时 vector，直接用两个原生 int 放进寄存器！
        int curr_start = intervals[0][0];
        int curr_end = intervals[0][1];
        
        for (int i = 1; i < intervals.size(); ++i) {
            if (curr_end >= intervals[i][0]) {
                curr_end = max(curr_end, intervals[i][1]); // 寄存器级纯享极速
            } else {
                merged.push_back({curr_start, curr_end});
                curr_start = intervals[i][0];
                curr_end = intervals[i][1];
            }
        }
        merged.push_back({curr_start, curr_end});
        return merged;
    }
};
