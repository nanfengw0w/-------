#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> res;
    vector<int> path;
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        traverse(graph,0);
        return res;
    }
    void traverse(vector<vector<int>>& graph, int s){
        path.push_back(s);
        int n=graph.size();

        if(s==n-1){//s为当前节点，n-1为终点
            res.push_back(path);
            path.pop_back();
            return;
        }
        for(int v:graph[s]){
            traverse(graph,v);
        }
        path.pop_back();
    }
};


