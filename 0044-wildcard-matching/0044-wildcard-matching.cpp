
class Solution {
public:
    bool solve(string& s, int si, string& p, int pi) {

        // Both strings exhausted
        if (si == s.size() && pi == p.size())
            return true;

        // Pattern exhausted but string remains
        if (pi == p.size())
            return false;

        // String exhausted but pattern remains
        if (si == s.size()) {
            while (pi < p.size()) {
                if (p[pi] != '*')
                    return false;
                pi++;
            }
            return true;
        }

        // Character matches or ?
        if (s[si] == p[pi] || p[pi] == '?') {
            return solve(s, si + 1, p, pi + 1);
        }

        // Wildcard *
        if (p[pi] == '*') {

            bool caseA = solve(s, si, p, pi + 1);
            bool caseB = solve(s, si + 1, p, pi);

            return caseA || caseB;
        }

        return false;
    }

    bool solvetd(string& s, int si, string& p, int pi, vector<vector<int>>& dp) {

        // Both strings exhausted
        if (si == s.size() && pi == p.size())
            return true;

        // Pattern exhausted but string remains
        if (pi == p.size())
            return false;

        // String exhausted but pattern remains
        if (si == s.size()) {
            while (pi < p.size()) {
                if (p[pi] != '*')
                    return false;
                pi++;
            }
            return true;
        }
        if(dp[si][pi]!=-1){
            return dp[si][pi];
        }
        int ans=false;

        // Character matches or ?
        if (s[si] == p[pi] || p[pi] == '?') {
            ans= solvetd(s, si + 1, p, pi + 1,dp);
        }

        // Wildcard *
         else if (p[pi] == '*') {

            bool caseA = solvetd(s, si, p, pi + 1,dp);
            bool caseB = solvetd(s, si + 1, p, pi,dp);

            ans= caseA || caseB;
            
        }
        return dp[si][pi]=ans;

     
    }

    bool isMatch(string s, string p) {
        vector<vector<int>> dp(s.size() + 1, vector<int>(p.size() + 1, -1));
        return solvetd(s, 0, p, 0, dp);
    }
};
