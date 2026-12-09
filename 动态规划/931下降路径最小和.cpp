#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n=matrix.size();
        vector<vector<int>> dp(n,vector<int>(n));

        for(int c=0;c<n;c++){
            dp[0][c]=matrix[0][c];
        }
        for(int i=1;i<n;i++){
            for(int j=0;j<n;j++){
                int best=dp[i-1][j];
                if(j>0) best=min(best,dp[i-1][j-1]);
                if(j<n-1) best=min(best,dp[i-1][j+1]);//上面这些都是在(i，j)上一层继承的最小值
                dp[i][j]=best+matrix[i][j];
            }
        }
        int ans=INT_MAX;
        for(int i=0;i<n;i++){
            ans=min(ans,dp[n-1][i]);
        }
        return ans;
    }
};

class Solution {
    int n;
    vector<vector<int>> memo;
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        n=matrix.size();
        memo.assign(n,vector<int>(n,INT_MAX));
        int res=INT_MAX;
        for(int i=0;i<n;i++){
            res=min(res,dp(matrix,n-1,i));
        }
        return res;
    }
    int dp(vector<vector<int>>& matrix,int i,int j){
        if(i<0||i>=n||j<0||j>=n)
            return INT_MAX;
        if(i==0)
            return matrix[i][j];
        if(memo[i][j]!=INT_MAX)
            return memo[i][j];
        memo[i][j]=matrix[i][j]+min({dp(matrix,i-1,j),dp(matrix,i-1,j-1),dp(matrix,i-1,j+1)});
        return memo[i][j];
    }
};


class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n=matrix.size();
        vector<int> dp(n);

        for(int c=0;c<n;c++){
            dp[c]=matrix[0][c];
        }
        for(int i=1;i<n;i++){
            vector<int> temp(n);
            for(int j=0;j<n;j++){
                int best=dp[j];
                if(j>0) best=min(best,dp[j-1]);
                if(j<n-1) best=min(best,dp[j+1]);//上面这些都是在(i，j)上一层继承的最小值
                temp[j]=best+matrix[i][j];
            }
            dp=temp;
        }
        int ans=INT_MAX;
        for(int i=0;i<n;i++){
            ans=min(ans,dp[i]);
        }
        return ans;
    }
};


class Solution {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n=matrix.size();
        vector<int> dp=matrix[0],temp(n);
        for(int i=1;i<n;i++){
            for(int j=0;j<n;j++){
                int best=dp[j];
                if(j>0) best=min(best,dp[j-1]);
                if(j<n-1) best=min(best,dp[j+1]);
                temp[j]=best+matrix[i][j];
            }
            dp.swap(temp);
        }
        return *min_element(dp.begin(),dp.end());
    }
};