class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> indexes;
        int n = nums.size();

        for(int i = 0; i<n; ++i) {
            indexes[nums[i]] = i;
        }

        for(const auto& operation : operations) {
            int idx = indexes[operation[0]];
            int newNum = operation[1];
            nums[idx] = newNum;
            indexes[newNum] = idx;
        }

        return nums;
    }
};