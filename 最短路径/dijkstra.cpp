#include <bits/stdc++.h>
using namespace std;

// adj[u] 存储 {邻接点 v, 边权 w}
vector<int> dijkstra(int n,int start,vector<vector<pair<int,int>>>& adj){
    vector<int> distTo(n,INT_MAX);
    distTo[start]=0;
    // 小根堆：按 {当前路径总权重, 节点编号} 排序
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<>> pq;
    pq.push({0,start});

    while(!pq.empty()){
        auto [d,u]=pq.top();
        pq.pop();
        // 懒删除：如果队首距离已经劣于已知最短路，跳过旧状态
        if(d>distTo[u]) continue;

        for(auto [v,w]:adj[u]){
            if(distTo[u]+w<distTo[v]){
                distTo[v]=distTo[u]+w;
                pq.push({distTo[v],v});
            }
        }
    }
    return distTo;
}



