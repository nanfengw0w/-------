#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> memo;
public:
    int minDistance(string word1, string word2) {
        int m=word1.size(),n=word2.size();
        memo.assign(m,vector<int>(n,-1));
        return dp(word1,m-1,word2,n-1);
    }
    int dp(string& word1,int m,string& word2,int n){
        if(m<0) return n+1;
        if(n<0) return m+1;
        if(memo[m][n]!=-1) return memo[m][n];
        if(word1[m]==word2[n])
            return memo[m][n]=dp(word1,m-1,word2,n-1);
        return memo[m][n]=min({
            dp(word1,m,word2,n-1),   // 插入
            dp(word1,m-1,word2,n),   // 删除
            dp(word1,m-1,word2,n-1)  // 替换
        })+1;
    }
};

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m=word1.size(),n=word2.size();
        vector<vector<int>> dp(m+1,vector<int>(n+1,0));
        for(int i=1;i<=m;i++) dp[i][0]=i;
        for(int j=1;j<=n;j++) dp[0][j]=j;
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(word1[i-1]==word2[j-1]){
                    dp[i][j]=dp[i-1][j-1];
                }else{
                    dp[i][j]=min({dp[i][j-1],dp[i-1][j],dp[i-1][j-1]})+1;
                }
            }
        }
        return dp[m][n];
    }
};