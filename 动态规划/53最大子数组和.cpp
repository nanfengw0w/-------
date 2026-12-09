#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int preSum=nums[0];
        int res=nums[0];
        for(int i=1;i<nums.size();i++){
            preSum=max(nums[i],preSum+nums[i]);
            res=max(res,preSum);
        }
        return res;
    }
};


class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int n=nums.size();
        vector<int> preSum(n+1);
        preSum[0]=0;
        for(int i=1;i<=n;i++){
            preSum[i]=preSum[i-1]+nums[i-1];
        }
        int res=INT_MIN;
        int minVal=INT_MAX;
        for(int i=0;i<n;i++){
            minVal=min(minVal,preSum[i]);
            res=max(res,preSum[i+1]-minVal);
        }
        return res;
    }
};