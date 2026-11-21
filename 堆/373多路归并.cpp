#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct Cmp{
        bool operator()(const vector<int>& a,const vector<int>& b){
            return (a[0]+a[1])>(b[0]+b[1]);
        }
    };
    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        priority_queue<vector<int>,vector<vector<int>>,Cmp> pq;
        int n1=nums1.size(),n2=nums2.size();
        for(int i=0;i<min(n1,k);i++){
            pq.push({nums1[i],nums2[0],0});
        }
        vector<vector<int>> res;
        while(k>0&&!pq.empty()){
            auto cur=pq.top();
            res.push_back({cur[0],cur[1]});
            pq.pop();

            int j= cur[2];
            if (j+1 < n2) {
                pq.push({cur[0], nums2[j+1], j+1});
            }
            k--;
        }
        return res;
    }

};