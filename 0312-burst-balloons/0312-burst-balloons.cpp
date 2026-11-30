class Solution {
public:
    int solve(int i, int j, vector<vector<int>>& dp, vector<int>& nums) {
        if(i+1==j) return 0;
        int res = -1;
        for(int k = i+1; k<j; ++k) {
            if(dp[i][k] == -1) dp[i][k] = solve(i, k, dp, nums);
            if(dp[k][j] == -1) dp[k][j] = solve(k, j, dp, nums);
            res = max(res, dp[i][k]+dp[k][j]+nums[k]*nums[i]*nums[j]);
        }
        return res;
    }
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n+2, vector<int>(n+2,-1));

        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        return solve(0, n+1, dp, nums);

    }
};