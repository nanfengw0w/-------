#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> res;
    vector<int> track;
    vector<bool> used;
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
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
            // 2. 剪枝：如果当前数和前一个数相同，且前一个数还没被选（刚撤销或被跳过），直接跳过
            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) 
                continue;
            track.push_back(nums[i]);
            used[i]=true;
            backtrack(nums);
            track.pop_back();
            used[i]=false;
        }
    }
};