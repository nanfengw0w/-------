#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<int> parent;
    int find(int x){
        if(parent[x]!=x)
            parent[x]=find(parent[x]);
        return parent[x];
    }
public:
    bool equationsPossible(vector<string>& equations) {
        parent.resize(26);
        for(int i=0;i<26;i++) parent[i]=i;
        for(auto cur:equations){
            if(cur[1]=='='){
                int rootU=find(cur[0]-'a');
                int rootV=find(cur[3]-'a');
                parent[rootV]=rootU;
            }
        }
        for(auto cur:equations){
            if(cur[1]=='!'){
                int rootU=find(cur[0]-'a');
                int rootV=find(cur[3]-'a');
                if(rootU==rootV)
                    return false;
            }
        }
        return true;
    }
};