class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) 
    {
        vector<vector<int>> graph(numCourses);
        vector<int> partOfDegree(numCourses, 0);
        vector<int> result;
        queue<int> q;

        // here will build the graph and count prerequisite courses
        for (int i = 0; i < prerequisites.size(); i++)
        {
            int course = prerequisites[i][0];
            int prereq = prerequisites[i][1];

            graph[prereq].push_back(course);
            partOfDegree[course]++;
        }

        // here it will start adding the courses that have no prerequisites
        for (int i = 0; i < numCourses; i++)
        {
            if (partOfDegree[i] == 0)
            {
                q.push(i);
            }
        }

        // here it will process the courses when they are completed
        while (!q.empty())
        {
            int current = q.front();
            q.pop();

            result.push_back(current);

            for (int i = 0; i < graph[current].size(); i++)
            {
                int next = graph[current][i];

                partOfDegree[next]--;

                if (partOfDegree[next] == 0)
                {
                    q.push(next);
                }
            }
        }
        // Check if all courses can be completed and check for a cycle
        if (result.size() != numCourses)
        {
            return {};
        }
        return result;   
    }
};
