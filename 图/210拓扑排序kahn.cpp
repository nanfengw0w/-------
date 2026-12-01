#include <bits/stdc++.h>
using namespace std;

// class Solution {
//     vector<bool> visited;
//     vector<bool> path;
//     vector<int> ans;
// public:
//     vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
//         vector<vector<int>> graph=build(prerequisites,numCourses);
//         visited.resize(numCourses,false);
//         path.resize(numCourses,false);
//         for(int i=0;i<numCourses;i++){
//             if(!traverse(graph,i))
//                 return vector<int>();
//         }
//         reverse(ans.begin(),ans.end());
//         return ans;
//     }
//     vector<vector<int>> build(vector<vector<int>>& prerequisites,int n){
//         vector<vector<int>> graph(n,vector<int>());
//         for(auto cur:prerequisites){
//             int to=cur[0];
//             int from=cur[1];
//             graph[from].push_back(to);
//         }
//         return graph;
//     }
//     bool traverse(vector<vector<int>>& graph,int cur){
//         if(path[cur]==true)
//             return false;
//         if(visited[cur]==true)
//             return true;
//         path[cur]=true;
//         visited[cur]=true;
//         for(auto v:graph[cur]){
//             if(!traverse(graph,v))
//                 return false;
//         }
//         ans.push_back(cur);
//         path[cur]=false;
//         return true;     
//     }
// };

//上述由207改编而来 不够优雅，下面写kahn

class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses,0);
        for(auto& cur:prerequisites){
            int to=cur[0];
            int from=cur[1];
            graph[from].push_back(to);
            indegree[to]++;
        }
        queue<int> q;
        for(int i=0;i<numCourses;i++){
            if(indegree[i]==0){
                q.push(i);
            }
        }
        vector<int> res;
        while(!q.empty()){
            int cur=q.front();
            q.pop();
            res.push_back(cur);
            for(auto& v:graph[cur]){
                indegree[v]--;
                if(indegree[v]==0)
                    q.push(v);
            }
        }
        return res.size()==numCourses?res:vector<int>();
    }
};

//以后只要写范围 for 循环遍历容器，只要元素不是 int、long long、char 这种基本类型，
//无脑写 for (const auto& x : container)，这一条习惯能帮你避开无数隐形超时。