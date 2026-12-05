
class Solution {
public:
    bool check(vector<int>& curr, vector<int>& prev) {
        if (curr[0] >= prev[0] &&
            curr[1] >= prev[1] &&
            curr[2] >= prev[2]) {
            return true;
        }
        return false;
    }

    int so(vector<vector<int>>& cuboids) {
        int n = cuboids.size();

        vector<int> curr(n + 1, 0);
        vector<int> next(n + 1, 0);

        for (int index = n - 1; index >= 0; index--) {
            for (int prev = index - 1; prev >= -1; prev--) {

                int include = 0;

                if (prev == -1 ||
                    check(cuboids[index], cuboids[prev])) {

                    int height = cuboids[index][2];
                    include = height + next[index + 1];
                }

                int exclude = next[prev + 1];

                curr[prev + 1] = max(include, exclude);
            }

            next = curr;
        }

        return next[0];
    }

    int maxHeight(vector<vector<int>>& cuboids) {

        for (auto &cuboid : cuboids) {
            sort(cuboid.begin(), cuboid.end());
        }

        sort(cuboids.begin(), cuboids.end());

        return so(cuboids);
    }
};
