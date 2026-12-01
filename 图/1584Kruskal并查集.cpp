#include <bits/stdc++.h>
using namespace std;

class Solution {
    struct Edge{
        int u,v,cost;//u 和 v 是这条边所连接的两个端点的编号
    };
    struct Cmp{
        bool operator()(const Edge& a, const Edge& b) const {
            return a.cost<b.cost;
        }
    };
    vector<int> parent;
    int find(int x){
        if(parent[x]!=x)
            parent[x]=find(parent[x]);
        return parent[x];
    }
    
    
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n=points.size();
        vector<Edge> edge;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                int x1=points[i][0];
                int y1=points[i][1];
                int x2=points[j][0];
                int y2=points[j][1];
                edge.push_back({i,j,abs(x1-x2)+abs(y1-y2)});
            }
        }
        
        sort(edge.begin(),edge.end(),Cmp());
        parent.resize(n,0);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
        int res=0;
        for(int i=0;i<edge.size()&&n>1;i++){
            int rootU=find(edge[i].u);
            int rootV=find(edge[i].v);
            if(rootU!=rootV){
                res+=edge[i].cost;
                parent[rootU]=parent[rootV];
                n--;
            }
        }
        return res;
    }
};