class MedianFinder {
private:
    // 左半区：最大堆 (C++ 默认就是 less<int>，最大堆)
    priority_queue<int> maxHeap; 
    
    // 右半区：最小堆 (你最熟悉的 greater<>)
    priority_queue<int, vector<int>, greater<>> minHeap; 

public:
    MedianFinder() {}
    
    void addNum(int num) {
        // 1. 无脑先塞入左半区 (最大堆)
        maxHeap.push(num);
        
        // 2. 隔离法则：把左半区目前最大的那个刺头，踢到右半区去
        // 这一步完美保证了左边永远 <= 右边
        minHeap.push(maxHeap.top());
        maxHeap.pop();
        
        // 3. 平衡法则：如果你规定的左半区必须 >= 右半区，发现右边人多了，就拿回来一个
        if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }
    
    double findMedian() {
        // 如果左边比右边长，说明总数是奇数，中位数就是左边多出来的那个堆顶
        if (maxHeap.size() > minHeap.size()) {
            return maxHeap.top();
        }
        // 如果一样长，总数是偶数，取两边堆顶的平均值
        return (maxHeap.top() + minHeap.top()) / 2.0;
    }
};