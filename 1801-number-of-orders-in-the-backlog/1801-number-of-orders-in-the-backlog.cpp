class Solution {
public:
    int getNumberOfBacklogOrders(vector<vector<int>>& orders) {
        int MOD = 1e9+7;
        int n = orders.size();
        map<int, int> sell;
        map<int, int> buy;
        unsigned long long result = 0;

        for(auto order : orders) {
            if(order[2] == 0) {
                while(!sell.empty() && order[1]>0 && sell.begin()->first <= order[0]) {
                    auto it = sell.begin();
                    auto& [price, amount] = *it;

                    int qty = min(amount, order[1]);
                    amount -= qty;
                    order[1] -= qty;
                    
                    result = result - qty;
                    
                    if(amount == 0) sell.erase(it);
                }
                if (order[1] > 0) {
                    buy[order[0]] += order[1];
                    result = result + order[1];
                }
            }
            else {
                while(!buy.empty() && order[1]>0 && prev(buy.end())->first >= order[0]) {
                    auto it = prev(buy.end());
                    auto& [price, amount] = *it;

                    int qty = min(amount, order[1]);
                    amount -= qty;
                    order[1] -= qty;

                    result = result - qty;

                    if(amount == 0) buy.erase(it);
                }
                if (order[1] > 0) {
                    sell[order[0]] += order[1];
                    result = result + order[1];
                }
            }
        }
        return (int)(result % MOD);
    }
};