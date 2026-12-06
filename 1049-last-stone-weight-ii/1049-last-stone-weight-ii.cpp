class Solution {
public:
    int totalsum;

    // 1. Simple Recursion
    int solve(vector<int>& stones, int i, int sum) {

        if (i == stones.size()) {
            return abs(sum);
        }

        // Take current stone as positive
        int pos = solve(stones, i + 1, sum + stones[i]);

        // Take current stone as negative
        int neg = solve(stones, i + 1, sum - stones[i]);

        return min(pos, neg);
    }

    // 2. Top-Down DP (Memoization)
    int solvetd(vector<int>& stones, int i, int sum, vector<vector<int>>& dp) {

        if (i == stones.size()) {
            return abs(sum);
        }

        // Shift sum to make negative indexes valid
        int index = sum + totalsum;

        if (dp[i][index] != -1) {
            return dp[i][index];
        }

        int pos = solvetd(stones, i + 1, sum + stones[i], dp);

        int neg = solvetd(stones, i + 1, sum - stones[i], dp);

        dp[i][index] = min(pos, neg);

        return dp[i][index];
    }
    int solvebu(vector<int>& stones) {

        int n = stones.size();

        vector<vector<int>> dp(n + 1, vector<int>(2 * totalsum + 1, 0));

        // Base case
        for (int sum = -totalsum; sum <= totalsum; sum++) {
            dp[n][sum + totalsum] = abs(sum);
        }

        // Fill DP table
        for (int i = n - 1; i >= 0; i--) {

            for (int j = -totalsum; j <= totalsum; j++) {

                int pos = INT_MAX;
                int neg = INT_MAX;

                int index = j + totalsum;

                if (j + stones[i] <= totalsum) {
                    pos = dp[i + 1][index + stones[i]];
                }

                if (j - stones[i] >= -totalsum) {
                    neg = dp[i + 1][index - stones[i]];
                }

                dp[i][index] = min(pos, neg);
            }
        }

        return dp[0][totalsum];
    }
     int solveso(vector<int>& stones) {

        int n = stones.size();

        // vector<vector<int>> dp(n + 1, vector<int>(2 * totalsum + 1, 0));
        vector<int>curr(2*totalsum+1);
          // vector<vector<int>> dp(n + 1, vector<int>(2 * totalsum + 1, 0));
        vector<int>next(2*totalsum+1);


        // Base case
        for (int sum = -totalsum; sum <= totalsum; sum++) {
            next[sum + totalsum] = abs(sum);
        }

        // Fill DP table
        for (int i = n - 1; i >= 0; i--) {

            for (int j = -totalsum; j <= totalsum; j++) {

                int pos = INT_MAX;
                int neg = INT_MAX;

                int index = j + totalsum;

                if (j + stones[i] <= totalsum) {
                    pos =next[index + stones[i]];
                }

                if (j - stones[i] >= -totalsum) {
                    neg = next[index - stones[i]];
                }

                curr[index] = min(pos, neg);
            }
            next=curr;
        }

        return curr[totalsum];
    }
    // int solve2(vector<int>&stones,int i,int sum){
    //     if(i==stones.size()){
    //         int g1sum=sum;
    //         int g2sum=totalsum-g1sum;
    //         return abs(g1sum-g2sum);
    //     }


    // }


    // Main function
    int lastStoneWeightII(vector<int>& stones) {

        totalsum = accumulate(stones.begin(), stones.end(), 0);

        // Recursion:
        // return solve(stones, 0, 0);

        // Memoization:
        vector<vector<int>> dp(stones.size(),
                               vector<int>(2 * totalsum + 1, -1));

        return solveso(stones);
    }
};