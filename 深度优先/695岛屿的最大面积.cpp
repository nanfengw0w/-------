#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m,n;
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        m=grid.size(),n=grid[0].size();
        int res=0;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(grid[i][j]==1){
                    int cur=0;
                    dfs(grid,i,j,cur);
                    res=max(res,cur);
                }
            }
        }
        return res;
    }
    void dfs(vector<vector<int>>& grid,int i,int j,int& area){
        if(i<0||j<0||i>=m||j>=n){
            return;
        }
        if(grid[i][j]==0){
            return;
        }
        grid[i][j]=0;
        area++;
        dfs(grid,i-1,j,area);
        dfs(grid,i+1,j,area);
        dfs(grid,i,j+1,area);
        dfs(grid,i,j-1,area);
    }
};