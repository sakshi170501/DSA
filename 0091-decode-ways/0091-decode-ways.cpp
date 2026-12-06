class Solution {
public:
    int solve(string& s, int index) {
        if (index == s.size()) {
            return 1;
        }
        if (s[index] == '0')
            return 0;
        int ways = solve(s, index + 1);
        if (index + 1 < s.size()) {
            int n = (s[index] - '0') * 10 + (s[index + 1] - '0');
            if (n >= 10 && n <= 26) {
                ways += solve(s, index + 2);
            }
        }
        return ways;
    }
    int solvetd(string& s, int index,vector<int>&dp) {
        if (index == s.size()) {
            return 1;
        }
        if (s[index] == '0')
            return 0;
        if(dp[index]!=-1){
            return dp[index];
        }
        int ways = solvetd(s, index + 1,dp);
        if (index + 1 < s.size()) {
            int n = (s[index] - '0') * 10 + (s[index + 1] - '0');
            if (n >= 10 && n <= 26) {
                ways += solvetd(s, index + 2,dp);
            }
        }
        dp[index]=ways;
        return dp[index];
    }


    int numDecodings(string s) { 
        vector<int>dp(s.size()+1,-1);
        return solvetd(s, 0,dp); }
};