#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m,n;
    vector<vector<int>> memo;
public:
    int minPathSum(vector<vector<int>>& grid) {
        m=grid.size();
        n=grid[0].size();
        memo.assign(m,vector<int>(n,-1));
        return dp(grid,0,0);
    }
    int dp(vector<vector<int>>& grid,int i,int j){
        if(i<0||i>=m||j<0||j>=n)
            return INT_MAX;
        if(i==m-1&&j==n-1)
            return grid[i][j];
        if (memo[i][j] != -1)
            return memo[i][j];
        return memo[i][j] = grid[i][j] + min(dp(grid, i, j + 1), dp(grid, i + 1, j));
    }
};

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dp(m, vector<int>(n));
        // 1. 起点初始化
        dp[0][0] = grid[0][0];
        // 2. 第一列（只能从上面走下来）
        for (int i = 1; i < m; ++i) {
            dp[i][0] = dp[i - 1][0] + grid[i][0];
        }
        // 3. 第一行（只能从左边走过来）
        for (int j = 1; j < n; ++j) {
            dp[0][j] = dp[0][j - 1] + grid[0][j];
        }
        // 4. 其余格子：从上方或左方选路径和更小的一侧转移
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
            }
        }

        return dp[m - 1][n - 1];
    }
};


class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<int> dp(n, INT_MAX);
        dp[0] = 0;

        for (int i = 0; i < m; ++i) {
            dp[0] += grid[i][0];
            for (int j = 1; j < n; ++j) {
                dp[j] = min(dp[j], dp[j - 1]) + grid[i][j];
            }
        }
        return dp[n - 1];
    }
};