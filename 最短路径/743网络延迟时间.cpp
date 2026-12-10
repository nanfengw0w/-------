#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>> adj(n+1);
        for(auto& cur:times){
            adj[cur[0]].push_back({cur[1],cur[2]});
        }
        vector<int> distTo(n+1,INT_MAX);
        distTo[k]=0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
        pq.push({0,k});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d>distTo[u]) continue;
            for(auto [v,w]:adj[u]){
                if(distTo[v]>w+distTo[u]){
                    distTo[v]=distTo[u]+w;
                    pq.push({distTo[v],v});
                }
            }
        }
        int res=0;
        for(int i=1;i<=n;i++){
            if(distTo[i]==INT_MAX) return -1;
            res=max(res,distTo[i]);
        }
        return res;
    }
};