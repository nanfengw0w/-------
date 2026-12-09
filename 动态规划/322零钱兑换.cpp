#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> memo;
    int coinChange(vector<int>& coins, int amount) {
        memo.assign(amount+1,INT_MIN);
        return dp(coins,amount);
    }
    int dp(vector<int>& coins, int amount){
        if(amount==0)
            return 0;
        if(amount<0)
            return -1;
        if(memo[amount]!=INT_MIN) return memo[amount];
        int res=INT_MAX;
        for(int coin:coins){
            int subProblem=dp(coins,amount-coin);
            if(subProblem==-1) continue;
            res=min(res,subProblem+1);
        }
        memo[amount]=(res==INT_MAX?-1:res);
        return memo[amount];
    }
};


class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount+1,INT_MAX);
        dp[0]=0;
        for(int i=0;i<dp.size();i++){
            for(int coin:coins){
                if(i<coin||dp[i-coin]==INT_MAX)
                    continue;
                dp[i]=min(dp[i],dp[i-coin]+1);
            }
        }
        return (dp[amount]==INT_MAX)?-1:dp[amount];
    }
};