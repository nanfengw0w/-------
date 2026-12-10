#include <bits/stdc++.h>
using namespace std;

// dist[i][j] 初始化为邻接矩阵（无边设为 1e9，dist[i][i] = 0）
void floyd(int n,vector<vector<int>>& dist){
    for(int k=0;k<n;k++){
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(dist[i][k]+dist[k][j]<dist[i][j]){
                    dist[i][j]=dist[i][k]+dist[k][j];
                }
            }
        }
    }
}
//当题目点数 $n \le 300$ 时，不用跑 $n$ 遍 Dijkstra，直接三重循环区间/插点 DP（注意：中转点 k 必须放在最外层循环）：