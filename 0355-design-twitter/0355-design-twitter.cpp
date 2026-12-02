class Twitter {
private:
    unordered_map<int, unordered_set<int>> followed; // key->followed
    unordered_map<int, vector<pair<int, int>>> tweets; //key-> tweets {timestamp, tweetId}
    int timestamp=0;
public:
    Twitter() {
    }
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].emplace_back(timestamp, tweetId);
        timestamp++;
    }
    
    vector<int> getNewsFeed(int userId) {
        vector<int> feed; // tweetId
        feed.reserve(10);
        unordered_map<int, int> cursor;
        
        vector<pair<pair<int, int>, int>> cand;
        if(!tweets[userId].empty()) {
            cand.emplace_back(tweets[userId].back(), userId);
        }
        for(const auto& follo : followed[userId]) {
            if(!tweets[follo].empty()) {
                cand.emplace_back(tweets[follo].back(), follo);
            }
        }
        priority_queue<pair<pair<int, int>, int>> pq(
            less<pair<pair<int, int>, int>>{},
            move(cand)
        );

        for (int i = 0; i<10 && !pq.empty(); ++i) {
            const auto [tweet, uId] = pq.top();
            const auto [ts, tId] = tweet;
            pq.pop();

            feed.push_back(tId);

            int offSet = ++cursor[uId];
            auto& tw = tweets[uId];
            if (offSet < tw.size()){
                pq.emplace(tw[tw.size() - 1 - offSet], uId);
            }
        }
        return feed;
    }
    
    void follow(int followerId, int followeeId) {
        followed[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        followed[followerId].erase(followeeId);
    }
};

/**
 * Your Twitter object will be instantiated and called as such:
 * Twitter* obj = new Twitter();
 * obj->postTweet(userId,tweetId);
 * vector<int> param_2 = obj->getNewsFeed(userId);
 * obj->follow(followerId,followeeId);
 * obj->unfollow(followerId,followeeId);
 */