
class Solution {
public:

    bool isSafe(int newx, int newy, int row, int col) {
        if(newx >= 0 && newy >= 0 &&
           newx < row && newy < col) {
            return true;
        }
        return false;
    }

    int minimumEffortPath(vector<vector<int>>& heights) {

        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > mini;

        int row = heights.size();
        int col = heights[0].size();

        int destx = row - 1;
        int desty = col - 1;

        vector<vector<int>> diff(
            row, vector<int>(col, INT_MAX)
        );

        diff[0][0] = 0;

        mini.push({0, {0, 0}});

        while(!mini.empty()) {

            auto toppair = mini.top();
            mini.pop();

            int currdiff = toppair.first;

            auto currnode = toppair.second;

            int x = currnode.first;
            int y = currnode.second;

            // Destination reached
            if(x == destx && y == desty) {
                return currdiff;
            }

            int dx[] = {-1, 0, 1, 0};
            int dy[] = {0, 1, 0, -1};

            for(int i = 0; i < 4; i++) {

                int newx = x + dx[i];
                int newy = y + dy[i];

                if(isSafe(newx, newy, row, col)) {

                    int maxdiff = max(
                        currdiff,
                        abs(heights[x][y] - heights[newx][newy])
                    );

                    if(maxdiff < diff[newx][newy]) {

                        diff[newx][newy] = maxdiff;

                        mini.push({
                            diff[newx][newy],
                            {newx, newy}
                        });
                    }
                }
            }
        }

        return 0;
    }
};
