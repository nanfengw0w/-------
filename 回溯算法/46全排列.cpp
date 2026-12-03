#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> res;
    vector<int> track;
    vector<bool> used;
public:
    vector<vector<int>> permute(vector<int>& nums) {
        used.assign(nums.size(),false);
        backtrack(nums);
        return res;
    }
    void backtrack(const vector<int>& nums){
        if(track.size()==nums.size()){
            res.push_back(track);
            return;
        }
        for(int i=0;i<nums.size();i++){
            if(used[i]) continue;
            track.push_back(nums[i]);
            used[i]=true;
            backtrack(nums);
            track.pop_back();
            used[i]=false;
        }
    }
};