class Solution {
public:
    int solve(string a, string b, int i, int j) {
        if (i == a.length() || j == b.length()) {
            return 0;
        }
        int ans = 0;
        if (a[i] == b[j]) {
            ans = 1 + solve(a, b, i + 1, j + 1);
        } else {
            ans = 0 + max(solve(a, b, i, j + 1), solve(a, b, i + 1, j));
        }
        return ans;
    }
    int solvemem(string& a, string& b, int i, int j, vector<vector<int>>& dp) {
        if (i == a.length() || j == b.length()) {
            return 0;
        }
        if (dp[i][j] != -1) {
            return dp[i][j];
        }
        int ans = 0;
        if (a[i] == b[j]) {
            ans = 1 + solvemem(a, b, i + 1, j + 1, dp);
        } else {
            ans = 0 + max(solvemem(a, b, i, j + 1, dp),
                          solvemem(a, b, i + 1, j, dp));
        }
        dp[i][j] = ans;

        return dp[i][j];
    }
    int solvetab(string& a, string& b) {
        vector<vector<int>> dp(a.length() + 2,
                               vector<int>(b.length() + 2, 0));
        for (int i = a.length()-1; i >= 0; i--) {
            for (int j = b.length()-1; j >= 0; j--) {
                int ans = 0;
                if (a[i] == b[j]) {
                    ans = 1 + dp[i + 1][j + 1];
                } else {
                    ans = 0 + max(dp[i][j + 1],
                                 dp[i + 1][j]);
                }
                dp[i][j] = ans;
            }
        }
        return dp[0][0];
    }
     int solveSO(string& a, string& b) {
        // vector<vector<int>> dp(a.length() + 2,
        //                        vector<int>(b.length() + 2, 0));
        vector<int>curr(b.length()+1,0);
        vector<int>next(b.length()+1,0);
        for (int i = a.length()-1; i >= 0; i--) {
            for (int j = b.length()-1; j >= 0; j--) {
                int ans = 0;
                if (a[i] == b[j]) {
                    ans = 1 + next[j + 1];
                } else {
                    ans = 0 + max(curr[j + 1],
                                 next[j]);
                }
                curr[j] = ans;
            }
            next=curr;
        }
        return next[0];
    }
    int longestCommonSubsequence(string text1, string text2) {
        int i = 0;
        int j = 0;
        vector<vector<int>> dp(text1.length(), vector<int>(text2.length(), -1));

        return solvetab(text1, text2);
    }
};