# 算法学习笔记：回溯算法全家桶（子集/组合/排列与棋盘类）

本笔记系统梳理了 LeetCode 中 **9 道回溯算法（Backtracking）核心代表题**（78、77、90、39、46、47、51、52、37），提炼出**回溯万能决策树模板**以及**子集/组合/排列三大变体规律**和**棋盘约束回溯框架**。

---

## 一、 回溯算法核心思维与四大模板

回溯算法的本质就是**暴力穷举一棵多叉决策树**，在递归前“做选择”，递归后“撤销选择”。

### 模板 1：子集 / 组合问题（无重、不可复选）
* **核心特征**：元素顺序无关（`[1,2]` 和 `[2,1]` 算同一个），通过 `start` 参数控制下一层只能从 `i + 1` 开始选，保证不走回头路。
* **核心模板**：
```cpp
void backtrack(vector<int>& nums, int start) {
    // 1. 如果是【子集问题】，每个节点都是合法结果，直接收集：
    res.push_back(track);
    
    // 2. 如果是【组合问题】，到达指定长度 k 时才收集并返回：
    // if (track.size() == k) { res.push_back(track); return; }

    for (int i = start; i < nums.size(); i++) {
        track.push_back(nums[i]);   // 做选择
        backtrack(nums, i + 1);     // 递归进入下一层（不可复选所以是 i + 1）
        track.pop_back();           // 撤销选择
    }
}
```

### 模板 2：子集 / 组合去重（有重复元素、不可复选）
* **核心口诀**：**先排序（`sort`），再同层剪枝（`if (i > start && nums[i] == nums[i - 1]) continue;`）**。
* **原理解析**：排序后相同元素挨在一起。`i > start` 意味着当前正在同一层树枝上横向选择，跳过相同值即可避免生成一模一样的子树，同时不影响纵向深入（`i == start` 时允许选相同值）。

### 模板 3：组合可重复选（无重复元素、可复选）
* **核心改动**：递归传参时把 `i + 1` 改成 `i`，允许下一层继续选当前数字（同时必须加上 `total > target` 的终止条件，否则无限递归）。

### 模板 4：排列问题（元素顺序有关）
* **核心特征**：`[1,2]` 和 `[2,1]` 算不同结果，因此每次 `for` 循环都从 `0` 开始，改用 `used` 数组记录路径上已选过的元素下标。
* **有重复元素时的去重口诀**：先排序，再剪枝 `if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) continue;`（保证相同元素的相对顺序固定，前一个没被用过时后一个不能先用）。

---

## 二、 模块一：子集与组合问题（78、77、90、39）

### 1. [LeetCode 78] 子集（无重、不可复选）
* **思路**：遍历整棵决策树，把树上的**每一个节点**（从空集 `[]` 到全集）都加入 `res`。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> track;
public:
    vector<vector<int>> subsets(vector<int>& nums) {
        backtrack(nums, 0);
        return res;
    }
    void backtrack(vector<int>& nums, int index) {
        res.push_back(track); // 每个节点都是一个子集
        for (int i = index; i < nums.size(); i++) {
            track.push_back(nums[i]);
            backtrack(nums, i + 1);
            track.pop_back();
        }
    }
};
```

### 2. [LeetCode 77] 组合（无重、不可复选 + 长度剪枝）
* **思路**：等价于在 `[1..n]` 的子集树中，只收集第 `k` 层的节点。
* **高频剪枝优化**：如果剩余可选数字不够凑齐 `k` 个，直接停止循环。当前还需 `k - path.size()` 个数，因此 `i` 的上限最多到 `n - (k - path.size()) + 1`。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> path;
public:
    vector<vector<int>> combine(int n, int k) {
        backtrack(n, 1, k);
        return res;
    }
    void backtrack(int n, int start, int k) {
        if (path.size() == k) {
            res.push_back(path);
            return;
        }
        // 剪枝：剩余元素不足时提前结束循环
        for (int i = start; i <= n - (k - path.size()) + 1; i++) {
            path.push_back(i);
            backtrack(n, i + 1, k);
            path.pop_back();
        }
    }
};
```

### 3. [LeetCode 90] 子集 II（有重复元素、不可复选）
* **思路**：先对 `nums` 排序，在 `for` 循环横向遍历时跳过相邻重复元素 `i > start && nums[i] == nums[i - 1]`。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> track;
public: 
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        backtrack(nums, 0);
        return res;
    }
    void backtrack(vector<int>& nums, int start) {
        res.push_back(track);
        for (int i = start; i < nums.size(); i++) {
            if (i > start && nums[i] == nums[i - 1]) {
                continue; // 同层剪枝，避免重复子集
            }
            track.push_back(nums[i]);
            backtrack(nums, i + 1);
            track.pop_back();
        }
    }
};
```

### 4. [LeetCode 39] 组合总和（无重、可重复选）
* **思路**：每个数字可以无限次重复选取，因此下一层递归传入 `i` 而不是 `i + 1`（依然传 `i` 而不是 `0`，是为了避免 `[2,2,3]` 和 `[2,3,2]` 这种排列级重复）。当 `total > target` 时直接剪枝返回。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> track;
    int total = 0;
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        backtrack(candidates, 0, target);
        return res;
    }
    void backtrack(vector<int>& nums, int index, int target) {
        if (total > target) return;
        if (total == target) {
            res.push_back(track);
            return;
        }
        for (int i = index; i < nums.size(); i++) {
            track.push_back(nums[i]);
            total += nums[i];
            backtrack(nums, i, target); // 传 i，允许重复选当前元素
            track.pop_back();
            total -= nums[i];
        }
    }
};
```

---

## 三、 模块二：排列问题（46、47）

### 5. [LeetCode 46] 全排列（无重、不可复选）
* **思路**：每次从 `0` 到 `nums.size() - 1` 枚举所有数字，利用 `used[i]` 跳过已经在当前路径 `track` 中的数字。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> track;
    vector<bool> used;
public:
    vector<vector<int>> permute(vector<int>& nums) {
        used.assign(nums.size(), false);
        backtrack(nums);
        return res;
    }
    void backtrack(const vector<int>& nums) {
        if (track.size() == nums.size()) {
            res.push_back(track);
            return;
        }
        for (int i = 0; i < nums.size(); i++) {
            if (used[i]) continue;
            track.push_back(nums[i]);
            used[i] = true;
            backtrack(nums);
            track.pop_back();
            used[i] = false;
        }
    }
};
```

### 6. [LeetCode 47] 全排列 II（有重复元素、不可复选）
* **思路**：先 `sort` 排序。剪枝条件 `i > 0 && nums[i] == nums[i - 1] && !used[i - 1]` 保证**多个相同元素在排列中必须按固定顺序出现**（前一个没选时，后一个不能抢先被选），从而彻底消除重复排列。
* **完整代码**：
```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> track;
    vector<bool> used;
public:
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        used.assign(nums.size(), false);
        backtrack(nums);
        return res;
    }
    void backtrack(const vector<int>& nums) {
        if (track.size() == nums.size()) {
            res.push_back(track);
            return;
        }
        for (int i = 0; i < nums.size(); i++) {
            if (used[i]) continue;
            // 同层重复元素剪枝
            if (i > 0 && nums[i] == nums[i - 1] && !used[i - 1]) {
                continue;
            }
            track.push_back(nums[i]);
            used[i] = true;
            backtrack(nums);
            track.pop_back();
            used[i] = false;
        }
    }
};
```

---

## 四、 模块三：二维棋盘约束回溯（51、52、37）

### 7. [LeetCode 51] N 皇后 & [LeetCode 52] N 皇后 II
* **思路**：逐行（`row` 从 `0` 到 `n - 1`）放置皇后，每行枚举列 `col`。由于是从上往下放，检查合法性 `could(board, row, col)` 时**只需检查正上方、左上对角线、右上对角线**（下方还没放皇后，无需检查）。
* **51 题完整代码（52 题只需把 `res.push_back(board)` 改为 `res++` 即可）**：
```cpp
class Solution {
    vector<vector<string>> res;
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        backtrack(board, 0);
        return res;
    }
    void backtrack(vector<string>& board, int row) {
        if (row == board.size()) {
            res.push_back(board);
            return;
        }
        for (int col = 0; col < board.size(); col++) {
            if (could(board, row, col)) {
                board[row][col] = 'Q';
                backtrack(board, row + 1);
                board[row][col] = '.';
            }
        }
    }
    bool could(vector<string>& board, int row, int col) {
        int n = board.size();
        // 检查正上方列
        for (int i = 0; i < row; i++) {
            if (board[i][col] != '.') return false;
        }
        // 检查左上斜线
        for (int k = 1; row - k >= 0 && col - k >= 0; k++) {
            if (board[row - k][col - k] != '.') return false;
        }
        // 检查右上斜线
        for (int k = 1; row - k >= 0 && col + k < n; k++) {
            if (board[row - k][col + k] != '.') return false;
        }
        return true;
    }
};
```

### 8. [LeetCode 37] 解数独（只需找一个可行解的提前返回模型）
* **思路**：
  * **一维索引降维遍历**：把 `9 x 9` 的格子拉平为 `index` 从 `0` 到 `80`（`i = index / 9, j = index % 9`），避免写两层循环时状态传参混乱。
  * **找到唯一解立即终止**：递归函数返回 `bool`，一旦 `backtrack(board, index + 1)` 返回 `true`，说明整盘棋已合法填完，**直接一层层 `return true` 退出，绝不能执行后面的恢复现场 `board[i][j] = '.'`**（否则答案又被擦空了！）。
  * **3x3 宫格映射公式**：`(i / 3) * 3 + k / 3` 与 `(j / 3) * 3 + k % 3` 仅用单个 `0..8` 循环即可同时检查同行、同列、同九宫格。
* **完整代码**：
```cpp
class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        backtrack(board, 0);
    }
    bool backtrack(vector<vector<char>>& board, int index) {
        if (index == 81) return true; // 全部 81 格填完，找到唯一解
        int i = index / 9, j = index % 9;
        if (board[i][j] != '.') {
            return backtrack(board, index + 1);
        }
        for (char ch = '1'; ch <= '9'; ch++) {
            if (!could(board, i, j, ch)) continue;
            board[i][j] = ch;
            if (backtrack(board, index + 1)) return true; // 找到解立刻锁死返回，不撤销！
            board[i][j] = '.';
        }
        return false;
    }
    bool could(vector<vector<char>>& board, int i, int j, char cur) {
        for (int k = 0; k < 9; k++) {
            if (board[i][k] == cur) return false; // 同行
            if (board[k][j] == cur) return false; // 同列
            if (board[(i / 3) * 3 + k / 3][(j / 3) * 3 + k % 3] == cur) return false; // 同 3x3 宫
        }
        return true;
    }
};
```

---

## 五、 回溯刷题核心对比表

| 题型分类 | 决策树循环起点 | 下一层递归参数 | 去重前提与剪枝条件 | 典型例题 |
| :--- | :--- | :--- | :--- | :--- |
| **子集/组合（无重不可复选）** | `i = start` | `i + 1` | 无需去重 | 78、77 |
| **子集/组合（有重不可复选）** | `i = start` | `i + 1` | 先 `sort`；`i > start && nums[i] == nums[i-1]` | 90、40 |
| **子集/组合（无重可复选）** | `i = start` | `i` | 需加 `sum > target` 终止条件 | 39 |
| **排列（无重不可复选）** | `i = 0` | 传 `used` 数组 | 跳过 `used[i] == true` | 46 |
| **排列（有重不可复选）** | `i = 0` | 传 `used` 数组 | 先 `sort`；`i > 0 && nums[i] == nums[i-1] && !used[i-1]` | 47 |
| **棋盘类（找所有解 vs 找一解）** | 逐行或一维 `index` | `row + 1` 或 `index + 1` | 找一解时 `if (backtrack(...)) return true;` 防止撤销现场 | 51、52、37 |