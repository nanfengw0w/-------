#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> memo;
public:
    int longestCommonSubsequence(string text1, string text2) {
        memo.assign(text1.size(),vector<int>(text2.size(),-1));
        return dp(text1,0,text2,0);
    }
    int dp(string& a,int i,string& b,int j){
        if(i==a.length()||j==b.length())
            return 0;
        if (memo[i][j]!=-1) {
            return memo[i][j];
        }
        if(a[i]==b[j])
            return memo[i][j]=1+dp(a,i+1,b,j+1);
        else
            return memo[i][j]=max(dp(a,i+1,b,j),dp(a,i,b,j+1));
    }
};

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m=text1.size();
        int n=text2.size();
        vector<vector<int>> dp(m+1,vector<int>(n+1,0));
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(text1[i-1]==text2[j-1])
                    dp[i][j]=dp[i-1][j-1]+1;
                else
                    dp[i][j]=max(dp[i][j-1],dp[i-1][j]);
            }
        }
        return dp[m][n];
    }
};


class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m=text1.size(),n=text2.size();
        vector<int> pre(n+1,0),cur(n+1,0);
        for(int i=1;i<=m;i++){
            for(int j=1;j<=n;j++){
                if(text1[i-1]==text2[j-1])
                    cur[j]=pre[j-1]+1;
                else
                    cur[j]=max(cur[j-1],pre[j]);
            }
            swap(pre,cur);
        }
        return pre[n];
    }
};