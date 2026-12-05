#include <bits/stdc++.h>
using namespace std;

// class Solution {
//     vector<vector<int>> res;
//     vector<int> temp;
// public:
//     vector<vector<int>> subsets(vector<int>& nums) {
//         backtrack(nums,0);
//         return res;
//     }
//     void backtrack(vector<int>& nums,int index){
//         if(index==nums.size()){
//             res.push_back(temp);
//             return;
//         }
//         temp.push_back(nums[index]);
//         backtrack(nums,index+1);
//         temp.pop_back();
//         backtrack(nums,index+1);
//     }
// };




class Solution {
    vector<vector<int>> res;
    vector<int> track;
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        backtrack(nums,0);
        return res;
    }
    void backtrack(vector<int>& nums,int index){
        res.push_back(track);
        for(int i=index;i<nums.size();i++){
            track.push_back(nums[i]);
            backtrack(nums,i+1);
            track.pop_back();
        }
    }
};