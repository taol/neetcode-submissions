class Solution {
   public:
    int leastInterval(vector<char>& tasks, int n) {
        int counter[26] = {0};
        for (auto& t : tasks) {
            counter[t - 'A'] += 1;
        }
        priority_queue<int> pq;
        for (auto& count : counter) {
            if (count > 0) {
                pq.push(count);
            }
        }
        using freqTimestamp = pair<int, int>;
        queue<freqTimestamp> cooldown;

        int time = 0;
        while (!pq.empty() || !cooldown.empty()) {
            // 🚀 Staff 级高阶微操: Fast-Forward 时钟
            // 如果车间空了, CPU 本来只能空转 (Idle).
            // 与其 time++ 一步步干等, 不如直接把时钟快进到冷宫里第一个任务的解冻时间!
            if (pq.empty() && !cooldown.empty()) {
                time = max(time, cooldown.front().second);
            } else {
                // 如果有活干, 或者还没到快进的时候, 正常推进时间
                time++;
            }

            // 1. 查冷宫: 解冻时间到了吗? (注意: 同一时间可能有多个解冻? 不会, 因为每个 cycle
            // 只能执行一个)
            if (!cooldown.empty() && cooldown.front().second <= time) {
                pq.push(cooldown.front().first);  // 放回车间 (最大堆)
                cooldown.pop();
            }

            // 2. 车间干活
            if (!pq.empty()) {
                int remain_freq = pq.top() - 1;  // 执行一次, 频次-1
                pq.pop();

                // 3. 打入冷宫
                if (remain_freq > 0) {
                    cooldown.push({remain_freq, time + n + 1});
                }
            }
        }
        return time;
    }
};
