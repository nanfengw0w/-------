# 算法学习笔记：动态规划（DP）核心心法与六大高频模型模板

动态规划（Dynamic Programming）的本质是：**把原问题拆解为重叠子问题，通过保存子问题的最优解（状态）避免重复计算，并利用状态转移方程自底向上推导出全局最优解**。

## 一、 动态规划万能解题“五步曲”

遇到任何一道 DP 题，严格按以下五步推导，绝不凭空猜公式：

1. **确定 `dp` 数组及下标的含义**：`dp[i]` 或 `dp[i][j]` 到底代表什么物理意义？（最关键的一步，定义不清后面全乱）。
2. **推导状态转移方程**：`dp[i]` 可以由前面哪些已知状态推导出来？（分类讨论最后一步的选择）。
3. **初始化 `dp` 数组**：确定 Base Case（如 `dp[0]`、第一行/第一列），确保递推起点合法不越界。
4. **确定遍历顺序**：
   * 线性/网格 DP：通常正序从小到大遍历。
   * 背包问题：0-1 背包一维滚动数组**内层倒序**；完全背包一维滚动数组**内层正序**。
   * 区间 DP：按**区间长度**从短到长遍历。
5. **举例推导（打印 `dp` 数组）**：代入一个小样例手算一遍，验证转移方程和边界是否正确。

## 二、 六大高频 DP 模型与核心代码模板

### 模型 1：线性 DP（一维序列最优解）

* **适用场景**：打家劫舍、最大子数组和、爬楼梯、解码方法。
* **核心特征**：当前状态 `dp[i]` 只依赖前几个位置（如 `dp[i-1]`、`dp[i-2]`）。
* **核心模板**：

```cpp
vector<int> dp(n + 1, 0);
dp[0] = base0; dp[1] = base1;
for (int i = 2; i <= n; i++) {
    dp[i] = max(dp[i - 1], dp[i - 2] + nums[i - 1]); // 选或不选
}
```

### 模型 2：二维网格 DP（路径计数 / 最小路径和）

* **适用场景**：机器人走网格（62、63）、最小路径和（64）、三角形最小路径和（120）。
* **核心模板**：

```cpp
vector<vector<int>> dp(m, vector<int>(n, 0));
// 初始化首行与首列
for (int i = 1; i < m; i++) {
    for (int j = 1; j < n; j++) {
        dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
    }
}
```

### 模型 3：背包问题（0-1 背包 vs 完全背包）

* **适用场景**：分割等和子集（416）、零钱兑换（322）、零钱兑换 II（518）、目标和（494）。
* **核心口诀（一维空间压缩必背）**：
  * **0-1 背包**（每个物品只能选 **1 次**）：外层遍历物品，**内层容量 `j` 倒序遍历**（防止同一物品被重复放入）。
  * **完全背包**（每个物品可选 **无限次**）：外层遍历物品，**内层容量 `j` 正序遍历**。
* **核心模板**：

```cpp
// 【0-1 背包求最值】
for (int i = 0; i < nums.size(); i++) {
    for (int j = target; j >= nums[i]; j--) { // 倒序！
        dp[j] = max(dp[j], dp[j - nums[i]] + val[i]);
    }
}

// 【完全背包求最值 / 组合数】
for (int i = 0; i < coins.size(); i++) {
    for (int j = coins[i]; j <= amount; j++) { // 正序！
        dp[j] = min(dp[j], dp[j - coins[i]] + 1);
    }
}
```

### 模型 4：子序列 DP（LIS 最长递增子序列 vs LCS 最长公共子序列）

* **适用场景**：最长递增子序列（300）、最长公共子序列（1143）、编辑距离（72）。
* **核心特征**：
  * **单串子序列（300）**：`dp[i]` 表示**以 `nums[i]` 结尾**的最长递增子序列长度（必须以 `i` 结尾才能往后接！）。
  * **双串匹配（1143、72）**：`dp[i][j]` 表示 `s1[0..i-1]` 与 `s2[0..j-1]` 的匹配结果（多开一圈 `0` 行 `0` 列处理空串边界）。

### 模型 5：股票买卖状态机 DP（通用状态机框架）

* **适用场景**：买卖股票的最佳时机系列（121、122、123、188、309 含冷冻期、714 含手续费）。
* **核心模板（无交易次数限制 + 冷冻期）**：每天结束时只有两种状态：`hold`（手里有股票）、`unhold`（手里没股票）。

```cpp
int hold = -prices[0], unhold = 0;
for (int i = 1; i < n; i++) {
    int prevUnhold = unhold;
    unhold = max(unhold, hold + prices[i]); // 昨天就没持有，或今天卖出
    hold = max(hold, prevUnhold - prices[i]); // 昨天就持有，或今天买入
}
```

### 模型 6：区间 DP（自底向上合并区间）

* **适用场景**：最长回文子序列（516）、戳气球（312）、石子合并。
* **核心模板**：`dp[i][j]` 表示区间 `[i, j]` 的最优解，外层必须按**区间长度 `len` 从小到大**遍历，或 `i` 倒序、`j` 正序遍历。

## 三、 八大经典母题精讲与完整 AC 代码

### 1. [LeetCode 198] 打家劫舍（线性 DP 入门）

* **状态定义**：`dp[i]` 表示前 `i` 间房屋能偷窃到的最高金额。
* **转移方程**：第 `i` 间房只有“偷”或“不偷”两种选择：`dp[i] = max(dp[i - 1], dp[i - 2] + nums[i - 1])`。
* **完整 AC 代码（$O(1)$ 空间优化版）**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int rob(vector<int>& nums) {
        int prev2 = 0, prev1 = 0; // 分别代表 dp[i-2] 和 dp[i-1]
        for (int num : nums) {
            int cur = max(prev1, prev2 + num);
            prev2 = prev1;
            prev1 = cur;
        }
        return prev1;
    }
};
```

### 2. [LeetCode 53] 最大子数组和（线性 DP 连续子数组经典）

* **状态定义**：`dp[i]` 表示**以 `nums[i]` 结尾**的连续子数组的最大和。
* **转移方程**：前面的累加和 `dp[i-1]` 如果是正贡献就接上，如果是负累赘就直接从 `nums[i]` 另起炉灶：`dp[i] = max(nums[i], dp[i - 1] + nums[i])`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int curSum = nums[0], maxSum = nums[0];
        for (int i = 1; i < nums.size(); i++) {
            curSum = max(nums[i], curSum + nums[i]);
            maxSum = max(maxSum, curSum);
        }
        return maxSum;
    }
};
```

### 3. [LeetCode 416] 分割等和子集（0-1 背包存在性问题）

* **问题转化**：计算数组总和 `sum`，若为奇数直接返回 `false`；否则等价于**能否从数组中挑出若干个数（每个数只能用一次），恰好装满容量为 `target = sum / 2` 的背包**。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2 != 0) return false;
        int target = sum / 2;

        vector<bool> dp(target + 1, false);
        dp[0] = true; // 容量为 0 永远可以不选任何数凑出
        for (int num : nums) {
            // 0-1 背包必须倒序遍历容量
            for (int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j - num];
            }
        }
        return dp[target];
    }
};
```

### 4. [LeetCode 322] 零钱兑换（完全背包求最少硬币数）

* **状态定义**：`dp[j]` 表示凑出总金额 `j` 所需的最少硬币个数。
* **初始化技巧**：求最小值时，数组初始化为 `amount + 1`（代表正无穷不可达，比 `INT_MAX` 更安全，防止 `+ 1` 整数溢出），`dp[0] = 0`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, amount + 1);
        dp[0] = 0;
        for (int coin : coins) {
            // 完全背包硬币可重复选，正序遍历容量
            for (int j = coin; j <= amount; j++) {
                dp[j] = min(dp[j], dp[j - coin] + 1);
            }
        }
        return dp[amount] > amount ? -1 : dp[amount];
    }
};
```

### 5. [LeetCode 300] 最长递增子序列（LIS 单串子序列母题）

* **状态定义**：`dp[i]` 表示**以 `nums[i]` 结尾**的最长严格递增子序列的长度。
* **转移方程**：枚举 `i` 前面的所有位置 `j`（`0 <= j < i`），只要 `nums[i] > nums[j]`，`nums[i]` 就能接在 `nums[j]` 后面：`dp[i] = max(dp[i], dp[j] + 1)`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1); // 每个元素单独成序列，初始长度均为 1
        int res = 1;
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            res = max(res, dp[i]);
        }
        return res;
    }
};
```

### 6. [LeetCode 1143] 最长公共子序列（LCS 双串匹配母题）

* **状态定义**：`dp[i][j]` 表示 `text1` 的前 `i` 个字符与 `text2` 的前 `j` 个字符的最长公共子序列长度。
* **转移方程**：
  * 若 `text1[i - 1] == text2[j - 1]`：两个字符匹配成功，`dp[i][j] = dp[i - 1][j - 1] + 1`。
  * 若不相等：至少有一个字符不在公共子序列中，`dp[i][j] = max(dp[i - 1][j], dp[i][j - 1])`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size(), n = text2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        return dp[m][n];
    }
};
```

### 7. [LeetCode 72] 编辑距离（双串修改操作巅峰题）

* **状态定义**：`dp[i][j]` 表示将 `word1` 前 `i` 个字符转换成 `word2` 前 `j` 个字符的最少操作数。
* **初始化**：空串变成长度为 `j` 的串需要 `j` 次插入（`dp[0][j] = j`）；长度为 `i` 的串变成空串需要 `i` 次删除（`dp[i][0] = i`）。
* **转移方程**：若末位字符相同则免费跳过（`dp[i - 1][j - 1]`）；否则在**删除（`dp[i - 1][j]`）、插入（`dp[i][j - 1]`）、替换（`dp[i - 1][j - 1]`）**三者中取最小值 `+ 1`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]}) + 1;
                }
            }
        }
        return dp[m][n];
    }
};
```

### 8. [LeetCode 516] 最长回文子序列（区间 DP 母题）

* **状态定义**：`dp[i][j]` 表示字符串 `s` 在闭区间 `[i, j]` 内的最长回文子序列长度。
* **遍历方向**：由于 `dp[i][j]` 依赖左下角 `dp[i + 1][j - 1]`、正下方 `dp[i + 1][j]` 和正左方 `dp[i][j - 1]`，因此 **`i` 必须从下往上倒序遍历，`j` 必须从左往右正序遍历**。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int longestPalindromeSubseq(string s) {
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        for (int i = n - 1; i >= 0; i--) {
            dp[i][i] = 1; // 单个字符自身是长度为 1 的回文
            for (int j = i + 1; j < n; j++) {
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }
        return dp[0][n - 1];
    }
};
```

## 四、 动态规划高频避坑指南

1. **背包问题遍历顺序口诀（极易写反！）**：
   * **求组合数**（不讲究元素顺序，如 518 零钱兑换 II：`[1,2]` 和 `[2,1]` 算一种）：**外层遍历物品，内层遍历背包容量**。
   * **求排列数**（讲究元素顺序，如 377 组合总和 Ⅳ：`[1,2]` 和 `[2,1]` 算两种）：**外层遍历背包容量，内层遍历物品**。
2. **求最小值时的初始化陷阱**：
   * 千万不要直接初始化为 `INT_MAX`，因为状态转移时经常写 `dp[j - coin] + 1`，`INT_MAX + 1` 会直接触发有符号整数溢出变成负数！统一初始化为 `amount + 1` 或 `0x3f3f3f3f` 最安全。
3. **子数组（连续）vs 子序列（可不连续）**：
   * 看到“连续子数组”（如 53 题），`dp[i]` 必须定义为**严格以 `i` 结尾**，状态转移只看 `i - 1`；
   * 看到“子序列”（如 300 题），`dp[i]` 也定义为**严格以 `i` 结尾**，但需要枚举前面所有的 `0 .. i - 1` 寻找最优前驱。