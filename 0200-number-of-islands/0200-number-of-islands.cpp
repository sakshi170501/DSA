class Solution {
public:

    bool issafe(int newx, int newy, vector<vector<char>>& grid,
                vector<vector<bool>>& vis) {

        if (newx >= 0 && newy >= 0 &&
            newx < grid.size() && newy < grid[0].size() &&
            grid[newx][newy] == '1' &&
            !vis[newx][newy]) {

            return true;
        }
        else {
            return false;
        }
    }

    void bfs(int srcx, int srcy, vector<vector<char>>& grid,
             vector<vector<bool>>& vis) {

        queue<pair<int,int>> q;

        q.push({srcx, srcy});
        vis[srcx][srcy] = true;

        while (!q.empty()) {

            pair<int,int> frontnodepair = q.front();
            q.pop();

            int tempx = frontnodepair.first;
            int tempy = frontnodepair.second;

            int dx[] = {-1, 0, 1, 0};
            int dy[] = {0, 1, 0, -1};

            for (int i = 0; i < 4; i++) {

                int newx = tempx + dx[i];
                int newy = tempy + dy[i];

                if (issafe(newx, newy, grid, vis)) {

                    q.push({newx, newy});
                    vis[newx][newy] = true;
                }
            }
        }
    }

    int numIslands(vector<vector<char>>& grid) {

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<bool>> vis(n, vector<bool>(m, false));

        int count = 0;

        for (int i = 0; i < n; i++) {

            for (int j = 0; j < m; j++) {

                if (grid[i][j] == '1' && !vis[i][j]) {

                    bfs(i, j, grid, vis);

                    count++;
                }
            }
        }

        return count;
    }
};