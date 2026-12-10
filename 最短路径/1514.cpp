#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int,double>>>adj(n+1);
        for(int i=0;i<edges.size();i++){
            adj[edges[i][0]].push_back({edges[i][1],succProb[i]});
            adj[edges[i][1]].push_back({edges[i][0],succProb[i]});
        }
        vector<double> distTo(n+1,0);
        distTo[start_node]=1;
        priority_queue<pair<double,int>,vector<pair<double,int>>,less<>> pq;
        pq.push({1,start_node});
        while(!pq.empty()){
            auto [d,u]=pq.top();
            pq.pop();
            if(d<distTo[u])continue;
            if(u==end_node) return distTo[u];
            for(auto [v,w]:adj[u]){
                if(distTo[v]<w*distTo[u]){
                    distTo[v]=w*distTo[u];
                    pq.push({distTo[v],v});
                }
            }
        }
        return distTo[end_node];
    }
};