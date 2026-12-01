class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        int n = arrival.size();
        vector<int> servers(k, 0);

        set<int> available;
        for(int i = 0;i<k; ++i) {
            available.insert(i);
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> busy;


        vector<int> serverUsage(k, 0);
        int time=0;
        for(int i = 0; i<n; ++i) {
            time = arrival[i];
            while(!busy.empty() && busy.top().first <= time) {
                available.insert(busy.top().second);
                busy.pop();
            }
            if(available.empty()) continue;
            auto it = available.lower_bound(i%k);
            if(it == available.end()) {
                it = available.begin();
            }
            busy.emplace(time+load[i], *it);
            serverUsage[*it]++;
            available.erase(*it);
            // for(int x:servers) {
            //     cout << x <<", ";
            // }
            // cout << "time: " << time << endl;
        }
        vector<int> res;
        int maxUsage = -1;
        for(int i = 0; i<k; ++i) {
            if(serverUsage[i] > maxUsage) {
                maxUsage = serverUsage[i];
                res.clear();
                res.emplace_back(i);
            }
            else if(serverUsage[i] == maxUsage) {
                res.emplace_back(i);
            }
        }
        return res;
    }
};