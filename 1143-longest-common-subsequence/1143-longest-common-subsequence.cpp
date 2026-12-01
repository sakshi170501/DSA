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
    int solvemem(string &a, string &b, int i, int j, vector<vector<int>>& dp) {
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
    int longestCommonSubsequence(string text1, string text2) {
        int i = 0;
        int j = 0;
        vector<vector<int>> dp(text1.length(), vector<int>(text2.length(), -1));

        return solvemem(text1, text2, i, j, dp);
    }
};