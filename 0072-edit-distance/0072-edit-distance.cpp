class Solution {
public:
    int solve(string &word1, string &word2, int i, int j) {

        if(i >= word1.length()) {
            return word2.length() - j;
        }

        if(j >= word2.length()) {
            return word1.length() - i;
        }

        int ans = 0;

        if(word1[i] == word2[j]) {
            ans = 0 + solve(word1, word2, i+1, j+1);
        }
        else {
            // Insert
            int option1 = 1 + solve(word1, word2, i, j+1);

            // Delete
            int option2 = 1 + solve(word1, word2, i+1, j);

            // Replace
            int option3 = 1 + solve(word1, word2, i+1, j+1);

            ans = min(option1, min(option2, option3));
        }

        return ans;
    }
        int solvemem(string &word1, string &word2, int i, int j, vector<vector<int>>&dp) {

        if(i >= word1.length()) {
            return word2.length() - j;
        }

        if(j >= word2.length()) {
            return word1.length() - i;
        }
        if(dp[i][j]!=-1){
            return dp[i][j];
        }

        int ans = 0;

        if(word1[i] == word2[j]) {
            ans = 0 + solvemem(word1, word2, i+1, j+1,dp);
        }
        else {
            // Insert
            int option1 = 1 + solvemem(word1, word2, i, j+1,dp);

            // Delete
            int option2 = 1 + solvemem(word1, word2, i+1, j,dp);

            // Replace
            int option3 = 1 + solvemem(word1, word2, i+1, j+1,dp);

            ans = min(option1, min(option2, option3));
        }

        dp[i][j]=ans;
        return dp[i][j];
    }


    int minDistance(string &word1, string &word2) {
        int i = 0;
        int j = 0;
        vector<vector<int>>dp(word1.length(),vector<int>(word2.length(),-1));

        int ans = solvemem(word1, word2, i, j,dp);

        return ans;
    }
};