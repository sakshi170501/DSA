class Solution {
public:
    int recursion(vector<int>& arr, int curr, int prev) {
        if (curr >= arr.size()) {
            return 0;
        }
        int include = 0;
        if (prev == -1 || arr[curr] > arr[prev]) {
            include = 1 + recursion(arr, curr + 1, curr);
        }
        int exclude = 0 + recursion(arr, curr + 1, prev);
        int finalans = max(include, exclude);
        return finalans;
    }
    int topdown(vector<int>& arr, int curr, int prev, vector<vector<int>>& dp) {
        if (curr >= arr.size()) {
            return 0;
        }
        if (dp[curr][prev + 1] != -1) {
            return dp[curr][prev + 1];
        }
        int include = 0;
        if (prev == -1 || arr[curr] > arr[prev]) {
            include = 1 + topdown(arr, curr + 1, curr, dp);
        }
        int exclude = 0 + topdown(arr, curr + 1, prev, dp);
        int finalans = max(include, exclude);
        dp[curr][prev + 1] = finalans;
        return finalans;
    }
    int bottomup(vector<int>& arr) {
        int n = arr.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
        for (int curr = n - 1; curr >= 0; curr--) {
            for (int prev = curr - 1; prev >= -1; prev--) {
                int include = 0;
                if (prev == -1 || arr[curr] > arr[prev]) {
                    include = 1 + dp[curr + 1][curr + 1];
                }
                int exclude = 0 + dp[curr + 1][prev + 1];
                int finalans = max(include, exclude);
                dp[curr][prev + 1] = finalans;
            }
        }
        return dp[0][0];
    }

    int so(vector<int>& arr) {
        int n = arr.size();

        vector<int> curr(n + 1, 0);
        vector<int> next(n + 1, 0);

        for (int index = n - 1; index >= 0; index--) {
            for (int prev = index - 1; prev >= -1; prev--) {

                int include = 0;

                if (prev == -1 || arr[index] > arr[prev]) {
                    include = 1 + next[index + 1];
                }

                int exclude = next[prev + 1];

                curr[prev + 1] = max(include, exclude);
            }

            next = curr;
        }

        return next[0];
    }
    int solveBS(vector<int>&num){
        vector<int>ans;
        ans.push_back(num[0]);
        for(int i=1;i<num.size();i++){
            if(num[i]>ans.back()){
                ans.push_back(num[i]);
            }
            else{
                int index=lower_bound(ans.begin(),ans.end(),num[i])-ans.begin();
                ans[index]=num[i];
            }
        }
        return ans.size();
    }

    int lengthOfLIS(vector<int>& nums) {
        int prev = -1;
        int curr = 0;
        int n = nums.size();
        vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
        int ans = solveBS(nums);
        return ans;
    }
};