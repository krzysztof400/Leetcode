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
        if(valToKey.find(val) != valToKey.end()) {
            int key = valToKey[val];
            int exchangedVal = values.back();
            values[key] = exchangedVal;
            valToKey[exchangedVal] = key;
            values.pop_back();
            valToKey.erase(val);
            return true;
        }
        return false;
    }
    
    int getRandom() {
        int randomNum = rand() % values.size();
        return values[randomNum];
    }
};

/**
 * Your RandomizedSet object will be instantiated and called as such:
 * RandomizedSet* obj = new RandomizedSet();
 * bool param_1 = obj->insert(val);
 * bool param_2 = obj->remove(val);
 * int param_3 = obj->getRandom();
 */