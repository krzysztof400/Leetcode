class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> dp(n+2, vector<int>(n+2,0));

        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        for(int len =1; len<n+2; ++len) { //size of array
            for(int beg=0; beg<n+2-len; ++beg) { //starting index
                int end = beg + len;
                for(int k = beg+1; k<end; ++k) { //search fo optimal
                    dp[beg][end] = max(dp[beg][end], dp[beg][k] + dp[k][end] + nums[k] * nums[beg] * nums[end]);
                }
            }
        }
        return dp[0][n+1];
    }
};