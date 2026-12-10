#include <bits/stdc++.h>
using namespace std;

int bellmanFord(int n,vector<vector<int>>& edges,int src,int dst,int k){
    vector<int> dist(n,1e9);
    dist[src]=0;
    for(int i=0;i<=k;i++){
        vector<int> backup=dist; // 必须备份，保证本轮最多只多走 1 条边
        for(auto& e:edges){
            int u=e[0],v=e[1],w=e[2];
            if(backup[u]+w<dist[v]){
                dist[v]=backup[u]+w;
            }
        }
    }
    return dist[dst]==1e9?-1:dist[dst];
}

// 如果题目要求“最多经过 $k$ 站中转（即最多走 $k+1$ 条边）”，
// 直接外层循环 $k+1$ 轮松弛，每轮松弛前先备份上一轮的 dist 数组（防止同一轮里连续走多条边）：