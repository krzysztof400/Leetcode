class Solution {
private:
    vector<int> prefix;
public:
    Solution(vector<int>& w) {
        int n = w.size();
        prefix.resize(n);
        prefix[0] = w[0];
        for(int i = 1; i<n; ++i) {
            prefix[i] = prefix[i-1] + w[i];
        }
    }
    
    int pickIndex() {
        int sum = prefix[prefix.size()-1];
        int out = rand() % sum;
        auto it = lower_bound(prefix.begin(), prefix.end(), out+1);
        return it - prefix.begin();
    }
};

/**
 * Your Solution object will be instantiated and called as such:
 * Solution* obj = new Solution(w);
 * int param_1 = obj->pickIndex();
 */