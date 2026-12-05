#include <bits/stdc++.h>
using namespace std;


class Solution {
    vector<vector<int>> res;
    vector<int> track;
    int total=0;
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        backtrack(candidates,0,target);
        return res;
    }
    void backtrack(vector<int>& nums,int index,int target){
        if(total>target){
            return;
        }else if(total==target){
            res.push_back(track);
            return;
        }
        for(int i=index;i<nums.size();i++){
            track.push_back(nums[i]);
            total+=nums[i];
            backtrack(nums,i,target);
            track.pop_back();
            total-=nums[i];
        }
    }
};