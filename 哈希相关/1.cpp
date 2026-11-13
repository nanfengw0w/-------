#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,int> st; //<数值大小,索引>
        for(int i=0;i<nums.size();i++){
            int want=target-nums[i];
            if(st.find(want)!=st.end()){
                // return {i,st.find(want)->second};
                return {i,st[want]};
            }
            st[nums[i]]=i;
        }
        return {};
    }
};