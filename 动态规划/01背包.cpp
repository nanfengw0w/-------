// int[][] dp[N+1][W+1]
// dp[0][..] = 0
// dp[..][0] = 0

// for i in [1..N]:
//     for w in [1..W]:
//         dp[i][w] = max(
//             把物品 i 装进背包,
//             不把物品 i 装进背包
//         )
// return dp[N][W]


#include <bits/stdc++.h>
using namespace std;

int knapsack(int W, vector<int>& wt, vector<int>& val) {
    int N = wt.size();
    // base case 已初始化
    vector<vector<int>> dp(N + 1, vector<int>(W + 1));
    for (int i = 1; i <= N; i++) {
        for (int w = 1; w <= W; w++) {
            if (w - wt[i - 1] < 0) {
                // 这种情况下只能选择不装入背包
                dp[i][w] = dp[i - 1][w];
            } else {
                // 装入或者不装入背包，择优
                dp[i][w] = max(
                    dp[i - 1][w - wt[i-1]] + val[i-1], 
                    dp[i - 1][w]
                );
            }
        }
    }

    return dp[N][W];
}


// 计算第 i 行的任意格子 dp[i][w] 时，它依赖的两个状态 dp[i-1][...] 全部都在上一行（i-1 行）。
// 在进入第 i 轮循环之前，整个第 i-1 行就已经算完且再也不会被修改了。
// 因此，第 i 行内部无论从左往右算（1 -> W）还是从右往左算（W -> 1），读到的都是同一个 i-1 行，互不干扰。   