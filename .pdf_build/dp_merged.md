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

## 续篇 · 核心模板库与多解法进阶（新增）

> **复习策略说明**：考场上“空间压缩最优解”虽然优雅，但极易写错循环顺序或边界覆盖。本笔记完整保留**从“直观保底解法（记忆化搜索 / 二维 DP）”到“空间/时间最优解法（一维滚动 / Bitset / 二分）”的全套演进代码**，方便按需取用：思路卡壳或求稳时直接用二维/记忆化保底，追求极限性能时再升级为一维优化。

---

### 一、 考场直接默写：四大核心模板库

#### 模板 1：0-1 背包（二维稳妥版 vs 一维逆序压缩版）
* **二维保底版（推荐求稳使用）**：计算第 `i` 行时，依赖的 `dp[i - 1][...]` 全在上一行，**容量 `w` 正序、逆序都能写对，不易出错**。
* **一维压缩版**：省去第一维，内层容量**必须从大到小逆序**（防止同一轮内物品被重复选取）。

```cpp
// 【稳妥保底】二维 0-1 背包模板
int knapsack2D(int W, vector<int>& wt, vector<int>& val) {
    int N = wt.size();
    vector<vector<int>> dp(N + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= N; i++) {
        for (int w = 1; w <= W; w++) {
            if (w - wt[i - 1] < 0) {
                dp[i][w] = dp[i - 1][w]; // 装不下，只能不装
            } else {
                dp[i][w] = max(dp[i - 1][w - wt[i - 1]] + val[i - 1], dp[i - 1][w]);
            }
        }
    }
    return dp[N][W];
}

// 【空间优化】一维 0-1 背包模板（内层容量必须逆序）
int knapsack1D(int W, vector<int>& wt, vector<int>& val) {
    int N = wt.size();
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < N; i++) {
        for (int w = W; w >= wt[i]; w--) {
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
        }
    }
    return dp[W];
}
```

#### 模板 2：完全背包（二维稳妥版 vs 一维正序版）
* **核心规律**：每件物品可无限次使用。一维写法中，**求组合数时物品放外层、容量正序放内层**。

```cpp
// 1. 求凑成 amount 的【最少硬币数】
vector<int> dp(amount + 1, INT_MAX);
dp[0] = 0;
for (int i = 1; i <= amount; i++) {
    for (int coin : coins) {
        if (i >= coin && dp[i - coin] != INT_MAX) {
            dp[i] = min(dp[i], dp[i - coin] + 1);
        }
    }
}

// 2. 求凑成 amount 的【组合方案数】（外层物品，内层正序）
vector<unsigned int> dp(amount + 1, 0);
dp[0] = 1;
for (int coin : coins) {
    for (int i = coin; i <= amount; i++) {
        dp[i] += dp[i - coin];
    }
}
```

#### 模板 3：最长递增子序列（LIS）两种标准模板

```cpp
// 写法 A：经典 O(N^2) DP（最稳妥，dp[i] 严格定义为“必须以 nums[i] 结尾的最长递增子序列长度”）
int lengthOfLIS_DP(vector<int>& nums) {
    int n = nums.size(), ans = 0;
    vector<int> dp(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (nums[i] > nums[j]) dp[i] = max(dp[i], dp[j] + 1);
        }
        ans = max(ans, dp[i]);
    }
    return ans;
}

// 写法 B：贪心 + 二分 O(N log N)（适合大数据规模）
int lengthOfLIS_Binary(vector<int>& nums) {
    vector<int> tails;
    for (int x : nums) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}
```

#### 模板 4：双字符串 / 网格双行滚动数组模板（`pre` 与 `cur` + `swap`）
* **核心技巧**：当二维状态 `dp[i][j]` 同时依赖左上角 `dp[i-1][j-1]`、正上方 `dp[i-1][j]` 和正左方 `dp[i][j-1]` 时（如 1143 LCS、931 下降路径），开一维覆盖容易把 `dp[i-1][j-1]` 冲掉；直接开两个一维数组 `pre`（上一行）和 `cur`（当前行），每行结束执行 `swap(pre, cur)`，**既能把空间降到 $O(N)$，又完全不用担心覆盖顺序**。

---

### 二、 模块一：线性与网格路径 DP（509、53、64、931）

#### 1. [LeetCode 509] 斐波那契数（DP 三部曲演进范例）
* **题意**：斐波那契数 `F(0) = 0, F(1) = 1`，且 `F(n) = F(n - 1) + F(n - 2)`（$n > 1$），给定 `n` 计算 `F(n)`。
* **完整代码（记忆化搜索 $\rightarrow$ 一维 DP 数组 $\rightarrow$ 双变量滚动优化）**：

```cpp
// 解法 1：自顶向下记忆化搜索（注意 memo 大小需开 n + 1 防止访问 memo[n] 越界）
class SolutionMemo {
    vector<int> memo;
public:
    int fib(int n) {
        memo.assign(n + 1, -1);
        return dp(n);
    }
    int dp(int n) {
        if (n == 0 || n == 1) return n;
        if (memo[n] != -1) return memo[n];
        return memo[n] = dp(n - 1) + dp(n - 2);
    }
};

// 解法 2：自底向上一维 DP 数组
class SolutionDP {
public:
    int fib(int n) {
        if (n == 0 || n == 1) return n;
        vector<int> dp(n + 1, 0);
        dp[0] = 0;
        dp[1] = 1;
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        return dp[n];
    }
};

// 解法 3：O(1) 空间双变量滚动优化
class SolutionOpt {
public:
    int fib(int n) {
        if (n == 0 || n == 1) return n;
        int first = 0, second = 1;
        for (int i = 2; i <= n; i++) {
            int cur = first + second;
            first = second;
            second = cur;
        }
        return second;
    }
};
```

#### 2. [LeetCode 53] 最大子数组和（Kadane 线性 DP vs 前缀和差值法）
* **题意**：给定整数数组 `nums`，找出一个具有最大和的连续子数组（至少包含一个元素），返回其最大和。
* **完整代码（两种独立思路）**：

```cpp
// 解法 1：线性状态转移（定义 preSum 为以 nums[i] 结尾的最大子数组和）
class SolutionDP {
public:
    int maxSubArray(vector<int>& nums) {
        int preSum = nums[0];
        int res = nums[0];
        for (int i = 1; i < nums.size(); i++) {
            preSum = max(nums[i], preSum + nums[i]);
            res = max(res, preSum);
        }
        return res;
    }
};

// 解法 2：前缀和 + 维护历史最小前缀和（subarray(i..j) = preSum[j+1] - min(preSum[0..j])）
class SolutionPrefix {
public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();
        vector<int> preSum(n + 1);
        preSum[0] = 0;
        for (int i = 1; i <= n; i++) {
            preSum[i] = preSum[i - 1] + nums[i - 1];
        }
        int res = INT_MIN;
        int minVal = INT_MAX;
        for (int i = 0; i < n; i++) {
            minVal = min(minVal, preSum[i]);
            res = max(res, preSum[i + 1] - minVal);
        }
        return res;
    }
};
```

#### 3. [LeetCode 64] 最小路径和（记忆化搜索 $\rightarrow$ 二维 DP $\rightarrow$ 一维滚动压缩）
* **题意**：给定 $m \times n$ 非负整数网格 `grid`，每次只能向**下**或向**右**移动一步，求从左上角到右下角的最小路径数字总和。
* **完整代码（三层演进全保留）**：

```cpp
// 解法 1：自顶向下记忆化搜索（最贴近直觉，无需单独初始化首行首列）
class SolutionMemo {
    int m, n;
    vector<vector<int>> memo;
public:
    int minPathSum(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();
        memo.assign(m, vector<int>(n, -1));
        return dp(grid, 0, 0);
    }
    int dp(vector<vector<int>>& grid, int i, int j) {
        if (i < 0 || i >= m || j < 0 || j >= n) return INT_MAX;
        if (i == m - 1 && j == n - 1) return grid[i][j];
        if (memo[i][j] != -1) return memo[i][j];
        return memo[i][j] = grid[i][j] + min(dp(grid, i, j + 1), dp(grid, i + 1, j));
    }
};

// 解法 2：自底向上二维 DP（考场最稳妥，逻辑清晰不易出错）
class Solution2D {
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> dp(m, vector<int>(n));
        dp[0][0] = grid[0][0];
        for (int i = 1; i < m; ++i) dp[i][0] = dp[i - 1][0] + grid[i][0]; // 第一列
        for (int j = 1; j < n; ++j) dp[0][j] = dp[0][j - 1] + grid[0][j]; // 第一行
        for (int i = 1; i < m; ++i) {
            for (int j = 1; j < n; ++j) {
                dp[i][j] = min(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
            }
        }
        return dp[m - 1][n - 1];
    }
};

// 解法 3：一维滚动数组空间优化
class Solution1D {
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
```

#### 4. [LeetCode 931] 下降路径最小和（记忆化搜索 $\rightarrow$ 二维 DP $\rightarrow$ 双行 `swap` 滚动压缩）
* **题意**：给你一个 $n \times n$ 的方形整数数组 `matrix`，请你找出并返回通过 `matrix` 的**下降路径**的最小和。下降路径可以从第一行中的任何元素开始，每一步只能移动到下一行中**正下方、左下角或右下角**（即 `(i+1, j)`、`(i+1, j-1)`、`(i+1, j+1)`）的格子，直到最后一行。
* **核心注意**：因为 `(i, j)` 同时依赖上一行的 `j-1`、`j`、`j+1` 三个位置，压缩空间时使用 `dp`（上一行）和 `temp`（当前行）双数组配合 `dp.swap(temp)`，既不会覆盖同层数据，又免去了每轮重新分配内存的开销。
* **完整代码（四种写法全保留）**：

```cpp
// 解法 1：自顶向下记忆化搜索（注意矩阵元素可能为负数，memo 未计算初值需设为 INT_MAX）
class SolutionMemo {
    int n;
    vector<vector<int>> memo;
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        n = matrix.size();
        memo.assign(n, vector<int>(n, INT_MAX));
        int res = INT_MAX;
        for (int i = 0; i < n; i++) {
            res = min(res, dp(matrix, n - 1, i));
        }
        return res;
    }
    int dp(vector<vector<int>>& matrix, int i, int j) {
        if (i < 0 || i >= n || j < 0 || j >= n) return INT_MAX;
        if (i == 0) return matrix[i][j];
        if (memo[i][j] != INT_MAX) return memo[i][j];
        memo[i][j] = matrix[i][j] + min({dp(matrix, i - 1, j), dp(matrix, i - 1, j - 1), dp(matrix, i - 1, j + 1)});
        return memo[i][j];
    }
};

// 解法 2：自底向上二维 DP（最稳妥保底，首行直接初始化为 matrix[0]）
class Solution2D {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<vector<int>> dp(n, vector<int>(n));
        for (int c = 0; c < n; c++) {
            dp[0][c] = matrix[0][c];
        }
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int best = dp[i - 1][j];
                if (j > 0) best = min(best, dp[i - 1][j - 1]);
                if (j < n - 1) best = min(best, dp[i - 1][j + 1]); // 继承上一层三格最小值
                dp[i][j] = best + matrix[i][j];
            }
        }
        int ans = INT_MAX;
        for (int i = 0; i < n; i++) {
            ans = min(ans, dp[n - 1][i]);
        }
        return ans;
    }
};

// 解法 3：双一维数组滚动（每轮新建 temp 拷贝）
class Solution1DCopy {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> dp(n);
        for (int c = 0; c < n; c++) {
            dp[c] = matrix[0][c];
        }
        for (int i = 1; i < n; i++) {
            vector<int> temp(n);
            for (int j = 0; j < n; j++) {
                int best = dp[j];
                if (j > 0) best = min(best, dp[j - 1]);
                if (j < n - 1) best = min(best, dp[j + 1]);
                temp[j] = best + matrix[i][j];
            }
            dp = temp;
        }
        int ans = INT_MAX;
        for (int i = 0; i < n; i++) {
            ans = min(ans, dp[i]);
        }
        return ans;
    }
};

// 解法 4：双一维数组 + O(1) 指针交换（dp.swap(temp) 零拷贝极致优化）
class Solution1DSwap {
public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        vector<int> dp = matrix[0], temp(n);
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int best = dp[j];
                if (j > 0) best = min(best, dp[j - 1]);
                if (j < n - 1) best = min(best, dp[j + 1]);
                temp[j] = best + matrix[i][j];
            }
            dp.swap(temp);
        }
        return *min_element(dp.begin(), dp.end());
    }
};
```

---

### 三、 模块二：子序列与双字符串 DP（300、354、1143、72）

#### 5. [LeetCode 300] 最长递增子序列
* **题意**：给你一个整数数组 `nums`，找到其中最长严格递增子序列的长度。
* **核心注意**：`dp[i]` 的严格定义是**“必须以 `nums[i]` 结尾的最长严格递增子序列长度”**。
* **完整代码**：

```cpp
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        vector<int> dp(n, 1);
        int ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            ans = max(ans, dp[i]);
        }
        return ans;
    }
};
```

#### 6. [LeetCode 354] 俄罗斯套娃信封问题（二维降维 + 贪心二分 LIS）
* **题意**：给定信封宽高列表 `envelopes[i] = [w, h]`，当另一个信封的宽高都**严格大于**当前信封时才能套入，求最多能套几层。
* **核心避坑（同宽按高度降序）**：
  * 假设有 `[3, 3]` 和 `[3, 4]` 两个同宽信封：若同宽按高度正序排列成 `[3, 3], [3, 4]`，提取高度 `[3, 4]` 求 LIS 会错误地把两个都选中；
  * **正确做法**：宽度升序，**同宽时按高度降序**排列为 `[3, 4], [3, 3]`，高度序列为 `[4, 3]`（递减），求严格递增 LIS 时只能二选一，彻底规避同宽误嵌套。
* **完整代码**：

```cpp
class Solution {
public:
    struct Cmp {
        bool operator()(const vector<int>& a, const vector<int>& b) {
            if (a[0] == b[0]) return a[1] > b[1]; // 同宽按高度倒序
            return a[0] < b[0];                    // 宽度升序
        }
    };
    
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(), envelopes.end(), Cmp());
        vector<int> tails;
        for (const auto& env : envelopes) {
            int h = env[1];
            auto it = lower_bound(tails.begin(), tails.end(), h);
            if (it == tails.end()) {
                tails.push_back(h);
            } else {
                *it = h;
            }
        }
        return tails.size();
    }
};
```

#### 7. [LeetCode 1143] 最长公共子序列（LCS：记忆化搜索 $\rightarrow$ 二维 DP $\rightarrow$ 双行滚动压缩）
* **题意**：给定两个字符串 `text1` 和 `text2`，返回这两个字符串的**最长公共子序列**的长度（子序列不要求在原字符串中连续，但相对顺序必须一致）；如果不存在公共子序列，返回 `0`。
* **核心转移规律**：
  * 若 `text1[i - 1] == text2[j - 1]`，则这两个字符必然在公共子序列中：`dp[i][j] = dp[i - 1][j - 1] + 1`；
  * 若不相等，则至少有一个字符不在 LCS 中，取两种丢弃方案的最大值：`dp[i][j] = max(dp[i][j - 1], dp[i - 1][j])`。
* **完整代码（三层演进全保留）**：

```cpp
// 解法 1：自顶向下记忆化搜索（从下标 0 开始向后匹配）
class SolutionMemo {
    vector<vector<int>> memo;
public:
    int longestCommonSubsequence(string text1, string text2) {
        memo.assign(text1.size(), vector<int>(text2.size(), -1));
        return dp(text1, 0, text2, 0);
    }
    int dp(string& a, int i, string& b, int j) {
        if (i == a.length() || j == b.length()) return 0;
        if (memo[i][j] != -1) return memo[i][j];
        if (a[i] == b[j])
            return memo[i][j] = 1 + dp(a, i + 1, b, j + 1);
        else
            return memo[i][j] = max(dp(a, i + 1, b, j), dp(a, i, b, j + 1));
    }
};

// 解法 2：自底向上二维 DP 表（开 (m+1) x (n+1)，第 0 行和第 0 列天然为 0）
class Solution2D {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size(), n = text2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i - 1] == text2[j - 1])
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                else
                    dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
            }
        }
        return dp[m][n];
    }
};

// 解法 3：双行滚动数组空间优化（pre 存上一行 dp[i-1]，cur 存当前行 dp[i]，每轮 swap）
class Solution1DSwap {
public:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.size(), n = text2.size();
        vector<int> pre(n + 1, 0), cur(n + 1, 0);
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i - 1] == text2[j - 1])
                    cur[j] = pre[j - 1] + 1;
                else
                    cur[j] = max(cur[j - 1], pre[j]);
            }
            swap(pre, cur);
        }
        return pre[n];
    }
};
```

#### 8. [LeetCode 72] 编辑距离（记忆化搜索 vs 二维 DP 表）
* **题意**：给你两个单词 `word1` 和 `word2`，返回将 `word1` 转换成 `word2` 所使用的最少操作数（允许插入、删除、替换一个字符）。
* **完整代码（两种写法均保留）**：

```cpp
// 解法 1：自顶向下记忆化搜索（从字符串末尾往前匹配）
class SolutionMemo {
    vector<vector<int>> memo;
public:
    int minDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();
        memo.assign(m, vector<int>(n, -1));
        return dp(word1, m - 1, word2, n - 1);
    }
    int dp(string& word1, int m, string& word2, int n) {
        if (m < 0) return n + 1;
        if (n < 0) return m + 1;
        if (memo[m][n] != -1) return memo[m][n];
        if (word1[m] == word2[n])
            return memo[m][n] = dp(word1, m - 1, word2, n - 1);
        return memo[m][n] = min({
            dp(word1, m, word2, n - 1),    // 插入
            dp(word1, m - 1, word2, n),    // 删除
            dp(word1, m - 1, word2, n - 1) // 替换
        }) + 1;
    }
};

// 解法 2：自底向上二维 DP 表（开 (m+1) x (n+1) 处理空串边界）
class Solution2D {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size(), n = word2.size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        for (int i = 1; i <= m; i++) dp[i][0] = i;
        for (int j = 1; j <= n; j++) dp[0][j] = j;
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = min({dp[i][j - 1], dp[i - 1][j], dp[i - 1][j - 1]}) + 1;
                }
            }
        }
        return dp[m][n];
    }
};
```

---

### 四、 模块三：背包问题全系列演进（416、322、518）

#### 9. [LeetCode 416] 分割等和子集（二维 0-1 背包 $\rightarrow$ 一维逆序 $\rightarrow$ Bitset 优化）
* **题意**：给你一个只包含正整数的非空数组 `nums`，判断是否可以将数组分割成两个元素和相等的子集。
* **完整代码（三种写法全保留）**：

```cpp
// 解法 1：二维 0-1 背包（最稳妥保底，无需担心内层循环正序还是逆序）
class Solution2D {
public:
    bool canPartition(vector<int>& nums) {
        int sum = 0;
        for (auto num : nums) sum += num;
        if (sum % 2 != 0) return false;
        sum /= 2;
        int n = nums.size();
        vector<vector<bool>> dp(n + 1, vector<bool>(sum + 1, false));
        for (int i = 0; i <= n; i++) dp[i][0] = true;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= sum; j++) {
                if (j < nums[i - 1]) {
                    dp[i][j] = dp[i - 1][j];
                } else {
                    dp[i][j] = dp[i - 1][j] || dp[i - 1][j - nums[i - 1]];
                }
            }
        }
        return dp[n][sum];
    }
};

// 解法 2：一维空间压缩（内层容量必须从大到小逆序遍历）
class Solution1D {
public:
    bool canPartition(vector<int>& nums) {
        int sum = 0;
        for (auto num : nums) sum += num;
        if (sum % 2 != 0) return false;
        sum /= 2;
        int n = nums.size();
        vector<bool> dp(sum + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = sum; j >= 0; j--) { // 必须从大到小遍历
                if (j >= nums[i - 1]) {
                    dp[j] = dp[j] || dp[j - nums[i - 1]];
                }
            }
        }
        return dp[sum];
    }
};

// 解法 3：Bitset 位运算极限优化（既快又不会写错循环方向）
class SolutionBitset {
public:
    bool canPartition(vector<int>& nums) {
        int sum = accumulate(nums.begin(), nums.end(), 0);
        if (sum & 1) return false;
        int target = sum >> 1;
        bitset<10001> bits(1);
        for (int num : nums) {
            bits |= bits << num;
        }
        return bits[target];
    }
};
```

#### 10. [LeetCode 322] 零钱兑换（记忆化搜索 vs 完全背包递推）
* **题意**：给定不同面额的硬币 `coins` 和总金额 `amount`（每种硬币无限个），求凑成总金额所需的**最少硬币个数**，凑不出返回 `-1`。
* **完整代码（两种写法全保留）**：

```cpp
// 解法 1：自顶向下记忆化搜索
class SolutionMemo {
public:
    vector<int> memo;
    int coinChange(vector<int>& coins, int amount) {
        memo.assign(amount + 1, INT_MIN);
        return dp(coins, amount);
    }
    int dp(vector<int>& coins, int amount) {
        if (amount == 0) return 0;
        if (amount < 0) return -1;
        if (memo[amount] != INT_MIN) return memo[amount];
        int res = INT_MAX;
        for (int coin : coins) {
            int subProblem = dp(coins, amount - coin);
            if (subProblem == -1) continue;
            res = min(res, subProblem + 1);
        }
        memo[amount] = (res == INT_MAX ? -1 : res);
        return memo[amount];
    }
};

// 解法 2：自底向上一维 DP 递推
class SolutionDP {
public:
    int coinChange(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 0; i < dp.size(); i++) {
            for (int coin : coins) {
                if (i < coin || dp[i - coin] == INT_MAX) continue;
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
        return (dp[amount] == INT_MAX) ? -1 : dp[amount];
    }
};
```

#### 11. [LeetCode 518] 零钱兑换 II（二维完全背包稳妥版 vs 一维压缩版）
* **题意**：给定不同面额的硬币 `coins` 和总金额 `amount`（每种硬币无限个），计算并返回可以凑成总金额的**硬币组合数**。
* **完整代码（两种写法全保留）**：

```cpp
// 解法 1：二维完全背包（推荐求稳使用：dp[i][j] 表示前 i 个硬币凑出金额 j 的组合数）
class Solution2D {
public:
    int change(int amount, vector<int>& coins) {
        int n = coins.size();
        vector<vector<unsigned int>> dp(n + 1, vector<unsigned int>(amount + 1, 0));
        for (int i = 0; i <= n; i++) dp[i][0] = 1;
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= amount; j++) {
                if (j - coins[i - 1] >= 0) {
                    // 注意：完全背包可重复选，选第 i 个硬币时依然从第 i 行转移（dp[i][j - coins[i-1]]）
                    dp[i][j] = dp[i - 1][j] + dp[i][j - coins[i - 1]];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
        }
        return dp[n][amount];
    }
};

// 解法 2：一维空间优化（外层遍历硬币，内层正序遍历金额）
class Solution1D {
public:
    int change(int amount, vector<int>& coins) {
        vector<unsigned int> dp(amount + 1, 0);
        dp[0] = 1;
        for (int coin : coins) {
            for (int i = coin; i <= amount; i++) {
                dp[i] += dp[i - coin];
            }
        }
        return dp[amount];
    }
};
```

---

### 五、 考场防错速查备忘录

1. **背包求稳黄金法则（二维 vs 一维）**：
   * 考试如果拿不准一维背包内层该正序还是逆序，**直接开二维 `dp[N + 1][W + 1]`**：
     * **0-1 背包**选当前物品时看**上一行** `dp[i - 1][j - wt]`；
     * **完全背包**选当前物品时看**本行** `dp[i][j - wt]`。
   * 二维写法内层 `j` 永远从小到大正序遍历，绝对不会写反。
2. **双行滚动 `swap` 防覆盖技巧（931、1143 适用）**：
   * 当新状态同时依赖上一行的左、中、右多个格子（如左上角 `dp[i-1][j-1]`）时，**不要硬写单个一维数组**（极易被同层新值覆盖）；直接用 `pre` 和 `cur` 两个一维数组 + `swap(pre, cur)`，空间同样是 $O(N)$ 且逻辑与二维 DP 完全一致。
3. **记忆化搜索数组大小与特殊值标记**：
   * 像 `509` 题递归到 `dp(n)` 时，`memo` 数组必须开 `n + 1`（下标 `0..n`），开 `n` 会越界；
   * 像 `322` 题结果可能返回 `-1`，`memo` 初值需避开 `-1`（用 `INT_MIN`）；像 `931` 题矩阵本身可能含负数，`memo` 初值需设为 `INT_MAX`。
4. **组合方案数防中间溢出**：
   * 像 `518` 题虽然最终答案在 `int` 范围内，但某些中间不可达状态的累加路径可能超过 `INT_MAX`，DP 数组直接开 `unsigned int` 或 `long long` 最安全。
