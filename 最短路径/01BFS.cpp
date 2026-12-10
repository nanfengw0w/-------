#include <bits/stdc++.h>
using namespace std;

vector<int> zeroOneBfs(int n,int start,vector<vector<pair<int,int>>>& adj){
    vector<int> dist(n,INT_MAX);
    deque<int> dq;
    dist[start]=0;
    dq.push_front(start);

    while(!dq.empty()){
        int u=dq.front();
        dq.pop_front();
        for(auto [v,w]:adj[u]){ // w 只能是 0 或 1
            if(dist[u]+w<dist[v]){
                dist[v]=dist[u]+w;
                if(w==0) dq.push_front(v); // 0 权边放队首，优先扩展
                else dq.push_back(v);      // 1 权边放队尾，延后扩展
            }
        }
    }
    return dist;
}
//当图里只有“不花代价（权重 0）”和“花 1 点代价（权重 1）”两种移动方式时，用 deque 代替 priority_queue，把 $O(E \log E)$ 降到严格的线性 $O(V + E)$：