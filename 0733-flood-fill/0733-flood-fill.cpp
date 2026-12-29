class Solution {
public:

    bool issafe(int newx, int newy,
                map<pair<int,int>,bool>& vis,
                vector<vector<int>>& ans,
                vector<vector<int>>& image,
                int oldcolor) {

        if (newx >= 0 && newy >= 0 &&
            newx < image.size() &&
            newy < image[0].size() &&
            ans[newx][newy] == oldcolor &&
            !vis[{newx,newy}]) {

            return true;
        }
        else {
            return false;
        }
    }

    void dfs(int oldcolor, int newcolor,
             map<pair<int,int>,bool>& vis,
             vector<vector<int>>& ans,
             vector<vector<int>>& image,
             int sr, int sc) {

        vis[{sr,sc}] = true;
        ans[sr][sc] = newcolor;

        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};

        for (int i = 0; i < 4; i++) {

            int newx = sr + dx[i];
            int newy = sc + dy[i];

            if (issafe(newx, newy, vis, ans, image, oldcolor)) {

                dfs(oldcolor, newcolor, vis, ans, image, newx, newy);
            }
        }
    }

    vector<vector<int>> floodFill(vector<vector<int>>& image,
                                  int sr, int sc, int color) {

        vector<vector<int>> ans = image;

        int oldcolor = image[sr][sc];
        int newcolor = color;

        // Important edge case
        if (oldcolor == newcolor) {
            return ans;
        }

        map<pair<int,int>,bool> vis;

        dfs(oldcolor, newcolor, vis, ans, image, sr, sc);

        return ans;
    }
};