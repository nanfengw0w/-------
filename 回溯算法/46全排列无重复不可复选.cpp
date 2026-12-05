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


// class Solution {
// private:
//     void backtrack(vector<int>& nums, int start, vector<vector<int>>& res) {
//         if (start == nums.size()) {
//             res.push_back(nums);
//             return;
//         }
//         for (int i = start; i < nums.size(); ++i) {
//             swap(nums[start], nums[i]);       // 选择第i个元素作为当前位置的数
//             backtrack(nums, start + 1, res); // 递归处理下一个位置
//             swap(nums[start], nums[i]);       // 回溯，撤销选择
//         }
//     }

// public:
//     vector<vector<int>> permute(vector<int>& nums) {
//         vector<vector<int>> res;
//         backtrack(nums, 0, res);
//         return res;
//     }
// };