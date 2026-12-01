#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<int> parent;
    int find(int x){
        if(parent[x]!=x){
            parent[x]=find(parent[x]);
        }
        return parent[x];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        for(int i=0;i<n;i++){
            parent[i]=i;
        }
        vector<bool> ans;
        
        for(const auto& req:requests){
            int rootU=find(req[0]);
            int rootV=find(req[1]);

            if(rootU==rootV){
                ans.push_back(true);
                continue;
            }

            bool valid=true;
            for(const auto& res:restrictions){
                int rootX=find(res[0]);
                int rootY=find(res[1]);

                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                parent[rootU] = rootV; 
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }
        return ans;
    }
};