class Solution {
   public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);

        for (auto& prereq : prerequisites) {
            graph[prereq[1]].push_back(prereq[0]);
            indegree[prereq[0]] += 1;
        }

        queue<int> q;
        for (int i = 0; i < numCourses; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        int nodeCounter = 0;
        while (!q.empty()) {
            int f = q.front();
            q.pop();
            nodeCounter += 1;
            for (int i = 0; i < graph[f].size(); ++i) {
                int next = graph[f][i];
                indegree[next] -= 1;
                if (indegree[next] ==0)
                {
                    q.push(next);
                } 
            }
        }
        return nodeCounter == numCourses;
    }
};
