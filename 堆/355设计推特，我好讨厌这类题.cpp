#include <bits/stdc++.h>
using namespace std;

class Twitter {
private:
    struct Tweet{
        int id;
        int time;
    };
    struct Node{
        int uid;//用户id
        int idx;//用户的第x条推文
        int id;//帖子id
        int time;//时间
    };
    struct Cmp{
        bool operator()(const Node& a,const Node& b)const{
            return a.time<b.time;//大顶堆
        }
    };

    int timestamp=0;
    unordered_map<int,unordered_set<int>> following;//用户id和他的关注的人
    unordered_map<int,vector<Tweet>> tweets;//用户id 和他对应的帖子


public:
    Twitter() {
        
    }
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({tweetId,timestamp++});
    }
    
    vector<int> getNewsFeed(int userId) {
        priority_queue<Node,vector<Node>,Cmp> pq;
        if(!tweets[userId].empty()){
            int lastIndex=tweets[userId].size()-1;
            auto& t=tweets[userId][lastIndex]; //该用户最新的帖子，也就是最后发布的
            pq.push({userId,lastIndex,t.id,t.time});
        }
        for(int followeeId:following[userId]){
            if (!tweets[followeeId].empty()){
                int lastIndex=tweets[followeeId].size()-1;
                auto& t=tweets[followeeId][lastIndex]; //该用户最新的帖子，也就是最后发布的
                pq.push({followeeId,lastIndex,t.id,t.time});
            }
        }

        vector<int> res;
        while(!pq.empty()&&res.size()<10){
            auto cur=pq.top();
            res.push_back(cur.id);
            pq.pop();
            int Index=cur.idx-1;
            if(Index>=0){
                auto& t=tweets[cur.uid][Index];
                pq.push({cur.uid,Index,t.id,t.time});
            }
        }
        return res;
    }
    
    void follow(int followerId, int followeeId) {
        if(followeeId==followerId) return;
        following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};
