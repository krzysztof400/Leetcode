class Solution {
public:
    // {1,2,3,4}
    int solve(int i, int j, const vector<int>& values, vector<vector<int>>& dp) {
        if(j == i+1) {
            dp[i][j] = 0;
            return dp[i][j];
        }
        if(j == i+2) {
            dp[i][j] = values[i] * values[i+1] * values[i+2];
            return dp[i][j];
        }
        for(int k = i+1; k<j; ++k) {
            if (dp[i][k] == INT_MAX) dp[i][k] = solve(i, k, values, dp);
            if (dp[k][j] == INT_MAX) dp[k][j] = solve(k, j, values, dp);
            int newTrian = values[i] * values[j] * values[k];
            dp[i][j] = min(dp[i][j], newTrian + dp[i][k] + dp[k][j]);
        }
        return dp[i][j];
    }

    int minScoreTriangulation(vector<int>& values) {
        int n = values.size();
        vector<vector<int>> dp(n, vector<int>(n, INT_MAX));
        return solve(0, n-1, values, dp);
    }
};