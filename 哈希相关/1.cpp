#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        // map<数值大小，索引>
        unordered_map<int,int> valToIndex;
        for(int i=0;i<nums.size();i++){
            int need=target -nums[i];
            if(valToIndex.find(need)!=valToIndex.end()){
                return {valToIndex[need],i};
            }
            valToIndex[nums[i]]=i;
        }
        return {};
    }
};