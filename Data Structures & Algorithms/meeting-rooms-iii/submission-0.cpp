class Solution {
public:
    int mostBooked(int n, vector<vector<int>>& meetings) {
        // 1. 按会议开始时间升序排列
        sort(meetings.begin(), meetings.end());
        
        // 2. 空闲房间池 (Min-Heap)：永远把编号最小的房间放在堆顶
        priority_queue<int, vector<int>, greater<int>> availableRooms;
        for (int i = 0; i < n; ++i) {
            availableRooms.push(i);
        }
        
        // 3. 工作中房间池 (Min-Heap)：存放 pair<结束时间, 房间号>
        // ⚠️ 极度致命陷阱：结束时间必须用 long long，因为会议延期叠加会导致 int 溢出！
        using pii = pair<long long, int>;
        priority_queue<pii, vector<pii>, greater<pii>> busyRooms;
        
        // 4. 统计每个房间的使用次数
        vector<int> counts(n, 0);
        
        for (const auto& meeting : meetings) {
            long long start = meeting[0];
            long long duration = meeting[1] - meeting[0];
            
            // 阶段一：时间推进，回收所有在当前会议开始前已经结束的房间
            while (!busyRooms.empty() && busyRooms.top().first <= start) {
                availableRooms.push(busyRooms.top().second);
                busyRooms.pop();
            }
            
            // 阶段二：分配房间
            if (!availableRooms.empty()) {
                // 情况 A：有现成的空房。按照规则 1，直接取编号最小的
                int room = availableRooms.top();
                availableRooms.pop();
                
                counts[room]++;
                busyRooms.push({start + duration, room});
            } else {
                // 情况 B：全满，必须排队等待！
                // 去 busyRooms 找最早结束的那个房间
                auto [earliestEnd, room] = busyRooms.top();
                busyRooms.pop();
                
                counts[room]++;
                // 会议被强行延后，新的结束时间 = 房间腾出来的时间 + 会议原本的时长
                busyRooms.push({earliestEnd + duration, room});
            }
        }
        
        // 5. 结算：找出使用次数最多的房间（票数相同时，由于从 0 到 n-1 遍历，天然保留了最小编号）
        int maxCount = 0;
        int maxRoom = 0;
        for (int i = 0; i < n; ++i) {
            if (counts[i] > maxCount) {
                maxCount = counts[i];
                maxRoom = i;
            }
        }
        
        return maxRoom;
    }
};
