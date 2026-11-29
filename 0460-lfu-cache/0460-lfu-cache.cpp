class LFUCache {

struct Info {
    int freq;
    int value;
    list<int>::iterator it;
};

private:
    unordered_map<int, Info> val; // key->val,place in list 
    unordered_map<int, list<int>> LRU; // freq -> LRU list
    int minFreq=0;
    int capacity;

public:
    LFUCache(int cap) : capacity(cap) {
        val.reserve(capacity);
    }
    
    int get(int key) {
        auto pos = val.find(key);
        if(pos == val.end()) return -1;
        auto& [freq, value, it] = pos->second;
        ++freq;
        LRU[freq].splice(LRU[freq].end(), LRU[freq-1], it);
        if(LRU[freq-1].empty()) {
            LRU.erase(freq-1);
            if (freq-1 == minFreq) {
                ++minFreq;
            }
        }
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
            auto& [freq, oldValue, it] = val[key];
            ++freq;
            LRU[freq].splice(LRU[freq].end(), LRU[freq-1], it);
            if(LRU[freq-1].empty()) {
                LRU.erase(freq-1);
                if (freq-1 == minFreq) {
                    ++minFreq;
                }
            }
            oldValue = value;
        }

    }
};

/**
 * Your LFUCache object will be instantiated and called as such:
 * LFUCache* obj = new LFUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */