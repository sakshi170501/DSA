class Solution {
public:
    int solve(string& word1, string& word2, int i, int j) {

        if (i >= word1.length()) {
            return word2.length() - j;
        }

        if (j >= word2.length()) {
            return word1.length() - i;
        }

        int ans = 0;

        if (word1[i] == word2[j]) {
            ans = 0 + solve(word1, word2, i + 1, j + 1);
        } else {
            // Insert
            int option1 = 1 + solve(word1, word2, i, j + 1);

            // Delete
            int option2 = 1 + solve(word1, word2, i + 1, j);

            // Replace
            int option3 = 1 + solve(word1, word2, i + 1, j + 1);

            ans = min(option1, min(option2, option3));
        }

        return ans;
    }
    int solvemem(string& word1, string& word2, int i, int j,
                 vector<vector<int>>& dp) {

        if (i >= word1.length()) {
            return word2.length() - j;
        }

        if (j >= word2.length()) {
            return word1.length() - i;
        }
        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        int ans = 0;

        if (word1[i] == word2[j]) {
            ans = 0 + solvemem(word1, word2, i + 1, j + 1, dp);
        } else {
            // Insert
            int option1 = 1 + solvemem(word1, word2, i, j + 1, dp);

            // Delete
            int option2 = 1 + solvemem(word1, word2, i + 1, j, dp);

            // Replace
            int option3 = 1 + solvemem(word1, word2, i + 1, j + 1, dp);

            ans = min(option1, min(option2, option3));
        }

        dp[i][j] = ans;
        return dp[i][j];
    }
    int solvetab(string a, string b) {
        vector<vector<int>> dp(a.length() + 1, vector<int>(b.length() + 1, 0));
        for (int j = 0; j <= b.length(); j++) {
            dp[a.length()][j] = b.length() - j;
        }
        for (int i = 0; i <= a.length(); i++) {
            dp[i][b.length()] = a.length() - i;
        }
        for (int i = a.length() - 1; i >= 0; i--) {
            for (int j = b.length() - 1; j >= 0; j--) {
                int ans = 0;

                if (a[i] == b[j]) {
                    ans = 0 + dp[i + 1][j + 1];
                } else {
                    // Insert
                    int option1 = 1 + dp[i][j + 1];

                    // Delete
                    int option2 = 1 + dp[i + 1][j];

                    // Replace
                    int option3 = 1 + dp[i + 1][j + 1];

                    ans = min(option1, min(option2, option3));
                }
                dp[i][j]=ans;
            }
        }
        return dp[0][0];
    }
        int solvetabSO(string a, string b) {
        vector<int>curr(b.length()+1,0);
        vector<int>next(b.length()+1,0);

        for (int j = 0; j <= b.length(); j++) {
            next[j] = b.length() - j;
        }
        
        for (int i = a.length() - 1; i >= 0; i--) {
            curr[b.length()]=a.length()-i;
            for (int j = b.length() - 1; j >= 0; j--) {
                int ans = 0;

                if (a[i] == b[j]) {
                    ans = 0 + next[j + 1];
                } else {
                    // Insert
                    int option1 = 1 + curr[j + 1];

                    // Delete
                    int option2 = 1 + next[j];

                    // Replace
                    int option3 = 1 + next[j + 1];

                    ans = min(option1, min(option2, option3));
                }
                curr[j]=ans;
            
            }
            next=curr;

        }
        return next[0];
    }

    int minDistance(string& word1, string& word2) {
        int i = 0;
        int j = 0;
        vector<vector<int>> dp(word1.length(), vector<int>(word2.length(), -1));

        int ans = solvetabSO(word1, word2);

        return ans;
    }
};