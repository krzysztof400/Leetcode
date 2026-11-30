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
        vector<vector<int>> dp(n+2, vector<int>(n+2,0));

        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        for(int i =1; i<n+2; ++i) { //size of array
            for(int beg=0; beg<n+2-i; ++beg) { //starting index
                int end = beg + i;
                if (end == beg + 1) dp[beg][end] = 0;
                for(int k = beg+1; k<end; ++k) { //search fo optimal
                    dp[beg][end] = max(dp[beg][end], dp[beg][k] + dp[k][end] + nums[k] * nums[beg] * nums[end]);
                }
            }
        }
        return dp[0][n+1];
    }
};