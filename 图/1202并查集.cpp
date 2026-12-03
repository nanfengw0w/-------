#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<int> parent;
    int find(int x){
        if(parent[x]!=x)
            parent[x]=find(parent[x]);
        return parent[x];
    }
    void unite(int x,int y){
        int parentX=find(x),parentY=find(y);
        if(parentX!=parentY)
            parent[parentX]=parentY;
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n=s.size();
        parent.resize(n);
        for(int i=0;i<n;i++)
            parent[i]=i;
        for(auto& p:pairs){
            unite(p[0],p[1]);
        }
        vector<vector<int>> idxGroup(n);
        vector<string> charGroup(n);
        for(int i=0;i<n;i++){
            int root=find(i);
            idxGroup[root].push_back(i);
            charGroup[root].push_back(s[i]);
        }

        // 每个连通分量内部排序并回填
        for(int i=0;i<n;i++){
            if(idxGroup[i].empty()) continue;
            sort(charGroup[i].begin(),charGroup[i].end());
            for(int j=0;j<idxGroup[i].size();j++){
                s[idxGroup[i][j]]=charGroup[i][j];
            }
        }
        return s;
    }
};