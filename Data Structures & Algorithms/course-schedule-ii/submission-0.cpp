class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        vector<int> courses;

        for(const auto& prereq : prerequisites)
        {
            graph[prereq[1]].push_back(prereq[0]);
            indegree[prereq[0]] += 1;
        }

        queue<int> q;

        for(int i = 0; i<numCourses; ++i)
        {
            if(indegree[i] == 0)
            {
                q.push(i);
            }
        }

        while(!q.empty())
        {
            int f = q.front();
            q.pop();
            courses.push_back(f);
            for(auto next : graph[f])
            {
                indegree[next] -= 1;
                if(indegree[next] == 0)
                {
                    q.push(next);
                }
            }
        }

        return courses.size() == numCourses ?  courses : vector<int>();
    }
};
