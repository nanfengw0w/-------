#include <bits/stdc++.h>
using namespace std;

// class Solution {
//     vector<long long> res;
// public:
//     vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
//         for(auto curTask:queries){
//             if(curTask[0]==1){
//                 nums[curTask[1]]=curTask[2];
//             }else{
//                 int left=curTask[1],right=curTask[2];
//                 long long temp=0;
//                 int count=1;
//                 while(left<=right){
//                     temp+=(long long)count*nums[left];
//                     count++;
//                     left++;
//                 }
//                 res.push_back(temp);
//             }
//         }
//         return res;
//     }
// };

class Solution {
    struct BIT{
        int n;
        vector<long long> tree;
        BIT(int n):n(n),tree(n+1,0){};

        
    };
    
public:
    vector<long long> rangeWeightedSum(vector<int>& nums, vector<vector<int>>& queries) {
        
    }
};