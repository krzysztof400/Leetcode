class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> indexes;
        int n = nums.size();

        for(int i = 0; i<n; ++i) {
            indexes[nums[i]] = i;
        }

        for(const auto& operation : operations) {
            nums[indexes[operation[0]]] = operation[1];
            indexes[operation[1]] = indexes[operation[0]];
        }

        return nums;
    }
};