#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        vector<int> color(graph.size(),0);
        //注意这个可能有多个独立的岛屿。比如0单独没有邻居，1 2 3 互相连接
        for(int i=0;i<graph.size();i++){
            if(color[i]==0){
                if(!traverse(graph,i,color,1))
                    return false;
            }
        }
        return true;
    }
    bool traverse(vector<vector<int>>& graph,int curIndex,vector<int>& color,int curColor){
        if (color[curIndex] != 0) {
            return color[curIndex] == curColor;
        }
        color[curIndex]=curColor;
        for(auto v:graph[curIndex]){
            if(!traverse(graph,v,color,curColor*(-1)))
                return false;
        }
        return true;
    }
};