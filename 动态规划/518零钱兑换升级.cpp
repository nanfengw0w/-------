#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        //dp[i][j]=使用前i个coins换取j金额的方式的数量
        vector<unsigned int> dp(amount+1,0);
        dp[0]=1;
        for(int coin:coins){
            for(int i=coin;i<=amount;i++){
                dp[i]+=dp[i-coin];
            }
        }
        return dp[amount];
    }
};

class Solution {
public:
    int change(int amount, vector<int>& coins) {
        int n=coins.size();
        vector<vector<unsigned int>> dp(n+1,vector<unsigned int>(amount+1,0));
        for(int i=0;i<=n;i++){
            dp[i][0]=1;
        }
        for (int i=1; i<=n; i++) {
            for (int j=1; j <= amount; j++)
                if (j-coins[i-1]>=0)
                    dp[i][j]=dp[i-1][j]+dp[i][j-coins[i-1]];
                else
                    dp[i][j] = dp[i - 1][j];
        }
        return dp[n][amount];
    }
};