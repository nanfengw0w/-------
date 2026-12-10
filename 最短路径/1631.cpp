#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m=heights.size(),n=heights[0].size();
        vector<vector<int>> distTo(m,vector<int>(n,INT_MAX));
        distTo[0][0]=0;
        priority_queue<tuple<int,int,int>,vector<tuple<int,int,int>>,greater<>>pq;
        pq.push({0,0,0});
        int dirs[4][2]={{-1,0},{1,0},{0,1},{0,-1}};
        while(!pq.empty()){
            auto [d,x,y]=pq.top();
            pq.pop();
            if(d>distTo[x][y]) continue;
            if(x==m-1&&y==n-1) return d;

            for(auto& dir:dirs){
                int nx=x+dir[0],ny=y+dir[1];
                if(nx>=0&&nx<m&&ny>=0&&ny<n){
                    int nd=max(d,abs(heights[x][y]-heights[nx][ny]));
                    if(nd<distTo[nx][ny]){
                        distTo[nx][ny]=nd;
                        pq.push({nd,nx,ny});
                    }
                }
            }
        }
        return 0;
    }
};