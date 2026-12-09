#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum=0;
        for(auto num:nums) sum+=num;
        if(sum%2!=0) return false;
        sum/=2;
        int n=nums.size();
        vector<vector<bool>> dp(n+1,vector<bool>(sum+1,false));
        for(int i=0;i<=n;i++){
            dp[i][0]=true;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=sum;j++){
                if(j<nums[i-1]){
                    dp[i][j]=dp[i-1][j];
                }else{
                    dp[i][j]=dp[i-1][j]||dp[i-1][j-nums[i-1]];
                }
            }
        }
        return dp[n][sum];
    }
};

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum=accumulate(nums.begin(),nums.end(),0);
        if(sum&1) return false;
        int target=sum>>1;
        bitset<10001> bits(1);
        for(int num:nums){
            bits|=bits<<num;
        }
        return bits[target];
    }
};


class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum=0;
        for(auto num:nums) sum+=num;
        if(sum%2!=0) return false;
        sum/=2;
        int n=nums.size();
        vector<bool> dp(sum+1,false);
        dp[0]=true;

        for(int i=1;i<=n;i++){
            for(int j=sum;j>=0;j--){//必须从大到小遍历
                if(j>=nums[i-1]){
                    dp[j]=dp[j]||dp[j-nums[i-1]];
                }
            }
        }
        return dp[sum];
    }
};