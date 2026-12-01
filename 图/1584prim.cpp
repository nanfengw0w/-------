#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n=points.size();
        vector<int> minDist(n,INT_MAX);//各个节点距离树的距离
        vector<bool> visited(n,false);//是否入树
        int res=0;
        minDist[0]=0;
        for(int i=0;i<n;i++){
            int u=-1;//要拿来更新的节点
            for(int j=0;j<n;j++){
                if(!visited[j]&&(u==-1||minDist[j]<minDist[u]))
                    u=j;
            }

            visited[u]=true;
            res+=minDist[u];
            for(int v=0;v<n;v++){
                if(!visited[v]){
                    minDist[v]=min(minDist[v],abs(points[u][0]-points[v][0])+abs(points[u][1]-points[v][1]));
                }
            }
        }
        return res;
    }
};