/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        priority_queue<int, vector<int>, greater<>> endsHeap;
        size_t maxOverlaps = 0;
        sort(intervals.begin(), intervals.end(), [](const Interval& a, const Interval& b){return a.start < b.start;});
        for(const auto& interval : intervals)
        {
            while(!endsHeap.empty() && endsHeap.top() <= interval.start)
            {
                endsHeap.pop();
            }
            endsHeap.push(interval.end);
            maxOverlaps = max(maxOverlaps, endsHeap.size());
        }    
        return maxOverlaps;
    }
};
