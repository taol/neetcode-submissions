class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        if (intervals.empty()) return 0;
        
        // 1. 先得 sort (默认按开始时间排序)
        sort(intervals.begin(), intervals.end());
        
        int remove_count = 0;
        int prev_end = intervals[0][1]; // 记录前一个线段的结束时间
        
        // 2. 遍历
        for (int i = 1; i < intervals.size(); ++i) {
            // 3. 如果有两个 overlap (当前起步时间 < 前一个的结束时间)
            if (intervals[i][0] < prev_end) {
                remove_count++; // 必须 remove 掉一个
                
                // 4. 原则：谁的结束时间比较晚，那个剔除掉！
                // 我们保留两者中【较小】的那个结束时间，抛弃【较大】的那个
                prev_end = min(prev_end, intervals[i][1]); 
            } 
            else {
                // 没有 overlap，继续往后走，更新边界
                prev_end = intervals[i][1];
            }
        }
        
        return remove_count;
    }
};