class LFUCache {

struct Info {
    int freq;
    int realValue;
    list<int>::iterator it;
};

private:
    unordered_map<int, Info> val; // key->val,place in list 
    unordered_map<int, list<int>> LRU; // freq -> LRU list
    int minFreq=0;
    
    int capacity;

public:
    LFUCache(int cap) : capacity(cap) {}
    
    int get(int key) {
        if(val.find(key) == val.end()) return -1;
        auto [freq, value, it] = val[key];
        ++freq;
        LRU[freq].splice(LRU[freq].end(), LRU[freq-1], it);
        if(freq-1 == minFreq && LRU[freq-1].empty()) {
            ++minFreq;
        }
        val[key].freq++;
        return value;
    }
    
    void put(int key, int value) {
        if(val.find(key) == val.end()) {
            if(val.size() == capacity) {
                val.erase(LRU[minFreq].front());
                LRU[minFreq].pop_front();
            }
            minFreq=1;
            LRU[1].emplace_back(key);
            val[key] = {1, value, prev(LRU[1].end(), 1)};
        }
        else {
            auto [freq, oldValue, it] = val[key];
            ++freq;
            LRU[freq].splice(LRU[freq].end(), LRU[freq-1], it);
            if(freq-1 == minFreq && LRU[freq-1].empty()) {
                ++minFreq;
            }
            val[key].freq++;
            val[key].realValue = value;
        }

    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */