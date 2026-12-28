class Solution {
public:
    void topsortbfs(int n, vector<int>& topoorder,
                    unordered_map<int, list<int>>& adjlist) {
        queue<int> q;
        map<int, int> indegree;
        for (auto i : adjlist) {
            for (auto nbr : i.second) {
                indegree[nbr]++;
            }
        }
        for (int node = 0; node < n; node++) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }
        while (!q.empty()) {
            int frontnode = q.front();
            q.pop();
            topoorder.push_back(frontnode);
            for (auto nbr : adjlist[frontnode]) {
                indegree[nbr]--;
                if (indegree[nbr] == 0) {
                    q.push(nbr);
                }
            }
        }
    }
vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        unordered_map<int, list<int>> adjlist;
        for (vector<int> i : prerequisites) {
            int u = i[0];
            int v = i[1];
            adjlist[v].push_back(u);
        }
        vector<int> toposort;
        topsortbfs(numCourses, toposort, adjlist);
        if (toposort.size() == numCourses) {
            return toposort;
        } else {
            return {};

            
        }
    }
};