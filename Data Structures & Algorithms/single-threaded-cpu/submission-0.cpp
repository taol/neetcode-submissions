class Solution {
public:
    vector<int> getOrder(vector<vector<int>>& tasks) {
        int n = tasks.size();
        
        // 1. 数据预处理 (Data Augmentation)
        // 组装成 [enqueueTime, processingTime, original_index]
        vector<array<int, 3>> extTasks(n);
        for (int i = 0; i < n; ++i) {
            extTasks[i] = {tasks[i][0], tasks[i][1], i};
        }
        
        // std::array 默认按第一个元素(enqueueTime)排序，完美契合需求
        sort(extTasks.begin(), extTasks.end());

        // 2. 调度引擎 (Min-Heap)
        // 载荷: pair<processingTime, index>
        // greater<> 自动实现：先比处理时间 (越小越优先)，时间相同比 index (越小越优先)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        
        vector<int> ans;
        long long time = 0; // ⚠️ 架构师防坑：时间累加极容易爆 int，必须用 long long
        int i = 0; // 指向 extTasks 的游标

        // 只要还有任务没进堆，或者堆里还有活没干完，就继续运转
        while (i < n || !pq.empty()) {
            
            // ⚠️ Fast-Forward 核心逻辑：
            // 如果工作台空了，千万别 time++ 死等，直接快进到下一个任务的到达时间！
            if (pq.empty() && time < extTasks[i][0]) {
                time = extTasks[i][0];
            }

            // 把当前时间 (及之前) 到达的所有任务，全部扔进工作台备选
            while (i < n && extTasks[i][0] <= time) {
                pq.push({extTasks[i][1], extTasks[i][2]});
                i++;
            }

            // 从工作台抓出一个当前最优的任务去执行
            auto [processTime, index] = pq.top();
            pq.pop();
            
            // 执行任务，时钟往前推，并记录该任务的 ID
            time += processTime;
            ans.push_back(index);
        }

        return ans;
    }
};