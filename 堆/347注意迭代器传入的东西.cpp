#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct Cmp{
        bool operator()(const pair<int,int>& a,const pair<int,int>& b)const{
            return a.second<b.second;
        }
    };
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int,int> mp;//数值对应出现次数
        for(int i=0;i<nums.size();i++){
            mp[nums[i]]++;
        }
        priority_queue<pair<int, int>, vector<pair<int, int>>, Cmp> pq(mp.begin(), mp.end());

        vector<int> res;
        while(k--){
            res.push_back(pq.top().first);
            pq.pop();
        }
        return res;
    }
};