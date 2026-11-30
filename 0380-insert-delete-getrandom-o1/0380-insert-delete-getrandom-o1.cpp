class RandomizedSet {
private:
    unordered_map<int, int> valToKey;// val -> index
    vector<int> values; // val
public:
    RandomizedSet() {}
    
    bool insert(int val) {
        if(valToKey.find(val) == valToKey.end()) {
            values.emplace_back(val);
            valToKey[val] = values.size()-1;
            return true;
        }
        return false;
    }
    
    bool remove(int val) {
        auto it = valToKey.find(val);
        if(it != valToKey.end()) {
            int key = it->second;
            int exchangedVal = values.back();

            values[key] = exchangedVal;
            valToKey[exchangedVal] = key;

            values.pop_back();
            valToKey.erase(it);
            return true;
        }
        return false;
    }
    
    int getRandom() {
        return values[rand() % values.size()];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */