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
    int solvetd(string& s, int index, vector<int>& dp) {
        if (index == s.size()) {
            return 1;
        }
        if (s[index] == '0')
            return 0;
        if (dp[index] != -1) {
            return dp[index];
        }
        int ways = solvetd(s, index + 1, dp);
        if (index + 1 < s.size()) {
            int n = (s[index] - '0') * 10 + (s[index + 1] - '0');
            if (n >= 10 && n <= 26) {
                ways += solvetd(s, index + 2, dp);
            }
        }
        dp[index] = ways;
        return dp[index];
    }
    int solvebu(string& s) {
        int k = s.size();

        vector<int> dp(k + 1, 0);

        dp[k] = 1;

        for (int index = k - 1; index >= 0; index--) {

            if (s[index] == '0') {
                dp[index] = 0;
                continue;
            }

            int ways = dp[index + 1];

            if (index + 1 < s.size()) {

                int n = (s[index] - '0') * 10 + (s[index + 1] - '0');

                if (n >= 10 && n <= 26) {
                    ways += dp[index + 2];
                }
            }

            dp[index] = ways;
        }

        return dp[0];
    }
    int solvebuSO(string& s) {
    int curr=0;
    int next1=1;
    int next2=0;

    for (int index = s.size() - 1; index >= 0; index--) {

        

        int ways =next1;

        if (index + 1 < s.size()) {

            int n = (s[index] - '0') * 10
                    + (s[index + 1] - '0');

            if (n >= 10 && n <= 26) {
                ways += next2;
            }
        }
        curr=(s[index]=='0')?0:ways;
        next2=next1;
        next1=curr;

    }

    return next1;
}
    int numDecodings(string s) {
        vector<int> dp(s.size() + 1, -1);
        return solvebuSO(s);
    }
};