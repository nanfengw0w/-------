#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> res;
    vector<int> track;

public:
    vector<vector<int>> findSubsequences(vector<int>& nums) {
        backtrack(nums, 0);
        return res;
    }

    void backtrack(vector<int>& nums, int index) {
        if (track.size() >= 2) 
            res.push_back(track);

        // 记录本层已经使用过的元素，防止同一层选出重复子序列
        unordered_set<int> used;

        for (int i = index; i < nums.size(); i++) {
            // 如果当前元素小于路径最后一个元素（不满足非递减），或者本层已经用过该值，直接跳过
            if ((!track.empty() && track.back() > nums[i]) || used.count(nums[i])) {
                continue;
            }

            used.insert(nums[i]);
            track.push_back(nums[i]);
            backtrack(nums, i + 1);
            track.pop_back();
        }
    }
};