# 算法学习笔记：回溯算法全家桶（子集/组合/排列/分割与棋盘网格类）

本笔记系统梳理了 LeetCode 中 **14 道回溯算法（Backtracking）核心代表题**（78、77、90、39、46、47、17、22、131、93、51、52、37、79），提炼出**回溯万能决策树模板**以及**子集/组合/排列/分割四大变体规律**和**棋盘网格约束回溯框架**。

## 一、 回溯算法核心思维与五大模板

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

### 模板 5：字符串分割问题（本质是“切一刀”的组合问题）

* **核心特征**：枚举子串的结束位置 `i`（从 `startIndex` 到 `s.size() - 1`），截取区间 `[startIndex, i]` 作为本刀切出的子串；若该子串满足合法性条件（如回文、合法 IP 段），则放入 `track` 并递归处理 `i + 1`。

## 二、 模块一：子集与组合问题（78、77、90、39）

### 1. [LeetCode 78] 子集（无重、不可复选）

* **题意**：给你一个元素**互不相同**的整数数组 `nums`，返回该数组所有可能的子集（幂集）。解集不能包含重复的子集。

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

* **题意**：给定两个整数 `n` 和 `k`，返回范围 `[1, n]` 中所有可能的 `k` 个数的组合。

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

* **题意**：给你一个**可能包含重复元素**的整数数组 `nums`，返回该数组所有可能的子集（幂集）。解集不能包含重复的子集。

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

* **题意**：给你一个**无重复元素**的正整数数组 `candidates` 和一个目标整数 `target`，找出 `candidates` 中可以使数字和为目标数 `target` 的所有不同组合。`candidates` 中的同一个数字可以**无限制重复被选取**。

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

## 三、 模块二：排列问题（46、47）

### 5. [LeetCode 46] 全排列（无重、不可复选）

* **题意**：给定一个**不含重复数字**的数组 `nums`，返回其所有可能的全排列（考虑元素顺序）。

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

* **题意**：给定一个**可包含重复数字**的序列 `nums`，按任意顺序返回所有**不重复**的全排列。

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

## 四、 模块三：多集合组合与括号生成（17、22）

### 7. [LeetCode 17] 电话号码的字母组合（多集合逐层映射组合）

* **题意**：给定一个仅包含数字 `2-9` 的字符串 `digits`，返回所有它能表示的九宫格字母组合（如 `2` 对应 `"abc"`，`3` 对应 `"def"`）。

* **思路**：不同位置从**各自独立的字符集合**中选一个字符，因此不需要 `start` 或 `used` 去重，直接用 `index` 表示当前处理到输入数字 `digits` 的第几位，当 `index == digits.size()` 时收集路径即可。

* **完整代码**：

```cpp
class Solution {
    vector<string> res;
    vector<string> temp = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    string track;
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) {
            return res;
        }
        backtrack(digits, 0);
        return res;
    }
    void backtrack(string& s, int index) {
        if (index == s.size()) {
            res.push_back(track);
            return;
        }
        int cur = s[index] - '0' - 2;
        for (int j = 0; j < temp[cur].size(); j++) {
            track.push_back(temp[cur][j]);
            backtrack(s, index + 1);
            track.pop_back();
        }
    }
};
```

### 8. [LeetCode 22] 括号生成（二叉树路径约束回溯）

* **题意**：数字 `n` 代表生成括号的对数，请你设计一个函数，用于能够生成所有可能的并且**有效的**括号组合。

* **思路**：用 `left` 和 `right` 分别记录**剩余可用**的左、右括号数量（初始均为 `n`）。合法括号序列在任意前缀中，**已用的左括号数必须** $\ge$ **已用的右括号数**，换算成剩余量即：`left <= right` 才合法。一旦 `left > right`（说明右括号用多了）或任一余量 `< 0`，立刻剪枝返回。

* **完整代码**：

```cpp
class Solution {
    vector<string> res;
    string track;
public:
    vector<string> generateParenthesis(int n) {
        backtrack(n, n);
        return res;
    }
    void backtrack(int left, int right) {
        if (left < 0 || right < 0) return;
        if (left > right) return; // 剩余左括号比右括号多，说明右括号放多了，非法剪枝
        if (left == 0 && right == 0) {
            res.push_back(track);
            return;
        }
        track.push_back('(');
        backtrack(left - 1, right);
        track.pop_back();

        track.push_back(')');
        backtrack(left, right - 1);
        track.pop_back();
    }
};
```

## 五、 模块四：字符串分割类回溯（131、93）

### 9. [LeetCode 131] 分割回文串

* **题意**：给你一个字符串 `s`，请你将 `s` 分割成一些子串，使每个子串都是**回文串**。返回 `s` 所有可能的分割方案。

* **思路**：把字符串切割问题抽象成组合问题。`startIndex` 表示当前待切割子串的起始下标，枚举切割点 `i`（`startIndex <= i < s.size()`），只有当子串 `s[startIndex..i]` 是回文串时，才将其截取放入 `track`，并递归切割 `i + 1`；当 `startIndex == s.size()` 时说明整串切割完毕。

* **完整代码**：

```cpp
class Solution {
    vector<vector<string>> res;
    vector<string> track;
public:
    vector<vector<string>> partition(string s) {
        backtrack(s, 0);
        return res;
    }
    void backtrack(const string& s, int startIndex) {
        if (startIndex == s.size()) {
            res.push_back(track);
            return;
        }
        for (int i = startIndex; i < s.size(); i++) {
            if (isPalindrome(s, startIndex, i)) {
                track.push_back(s.substr(startIndex, i - startIndex + 1));
                backtrack(s, i + 1);
                track.pop_back();
            }
        }
    }
    bool isPalindrome(const string& s, int left, int right) {
        while (left < right) {
            if (s[left] != s[right]) {
                return false;
            }
            left++;
            right--;
        }
        return true;
    }
};
```

### 10. [LeetCode 93] 复原 IP 地址（定段数切割 + 合法性剪枝）

* **题意**：给定一个只包含数字的字符串 `s`，通过插入三个点 `'.'` 复原出所有可能的**有效 IP 地址**（共 4 段，每段在 `0~255` 之间且不能有前导 `0`）。

* **思路**：本质是把字符串严格切成 **4 段**。

  * **递归深度剪枝**：当 `track.size() == 4` 时，必须同时满足 `index == s.size()`（恰好用完所有字符）才是合法 IP，否则直接 `return`。

  * **单段宽度与数值剪枝**：每段最多 `3` 位数字（`i < index + 3`），且 `flag(s, index, i)` 需拦截**前导零**（`right > left && s[left] == '0'`）和**数值超过 `255`** 的非法段。

* **完整代码**：

```cpp
class Solution {
    vector<string> res;
    vector<string> track;
public:
    vector<string> restoreIpAddresses(string s) {
        backtrack(s, 0);
        return res;
    }
    void backtrack(const string& s, int index) {
        if (track.size() == 4) {
            if (index == s.size()) {
                res.push_back(track[0] + '.' + track[1] + '.' + track[2] + '.' + track[3]);
            }
            return;
        }
        for (int i = index; i < s.size() && i < index + 3; i++) {
            if (flag(s, index, i)) {
                track.push_back(s.substr(index, i - index + 1));
                backtrack(s, i + 1);
                track.pop_back();
            }
        }
    }
    bool flag(const string& s, int left, int right) {
        if (right > left && s[left] == '0') {
            return false; // 长度大于 1 时不能有前导 0
        }
        int num = 0;
        for (int i = left; i <= right; i++) {
            num = num * 10 + (s[i] - '0');
            if (num > 255) {
                return false;
            }
        }
        return true;
    }
};
```

## 六、 模块五：二维棋盘与网格约束回溯（51、52、37、79）

### 11. [LeetCode 51] N 皇后 & [LeetCode 52] N 皇后 II

* **题意**：将 `n` 个皇后放置在 $n \times n$ 的棋盘上，使任意两个皇后不能处于同一行、同一列或同一斜线上。51 题返回所有棋盘摆放方案，52 题返回不同方案的总数。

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

### 12. [LeetCode 37] 解数独（只需找一个可行解的提前返回模型）

* **题意**：编写一个程序，通过填充空格（`'.'`）来解决 $9 \times 9$ 数独问题，使得数字 `1-9` 在每一行、每一列和每一个 $3 \times 3$ 宫内都只出现一次（题目保证只有唯一解）。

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

### 13. [LeetCode 79] 单词搜索（二维网格四方向路径匹配 + 原地标记回溯）

* **题意**：给定一个 $m \times n$ 二维字符网格 `board` 和一个字符串单词 `word`。如果 `word` 存在于网格中（按上下左右相邻单元格顺序连成，且同一单元格内的字母不允许被重复使用），返回 `true`；否则返回 `false`。

* **思路**：

  * **多源起点枚举**：外层双循环枚举网格中的每一个格子作为匹配起点（`board[i][j] == word[0]` 时触发回溯）。

  * **原地修改防重与回溯恢复**：同一条路径不能重复使用同一个格子，递归向下前先暂存 `char temp = board[row][col]` 并将其置为 `'#'` 标记已访问；四方向递归返回后必须恢复 `board[row][col] = temp`，避免影响其他分支的搜索。

* **完整代码**：

```cpp
class Solution {
    int rows, cols;
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
public:
    bool exist(vector<vector<char>>& board, string word) {
        rows = board.size();
        cols = board[0].size();
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (board[i][j] == word[0] && backtrack(board, word, 0, i, j))
                    return true;
            }
        }
        return false;
    }
    bool backtrack(vector<vector<char>>& board, string word, int index, int row, int col) {
        if (row < 0 || row >= rows || col < 0 || col >= cols || board[row][col] != word[index])
            return false;
        if (index == word.size() - 1)
            return true;
        char temp = board[row][col];
        board[row][col] = '#'; // 原地标记已访问

        for (int d = 0; d < 4; d++) {
            int nextRow = row + dirs[d][0];
            int nextCol = col + dirs[d][1];
            if (backtrack(board, word, index + 1, nextRow, nextCol)) {
                board[row][col] = temp;
                return true;
            }
        }
        board[row][col] = temp; // 撤销标记，恢复现场
        return false;
    }
};
```

## 七、 回溯刷题核心对比表

| 题型分类 | 决策树循环起点 | 下一层递归参数 | 去重前提与剪枝条件 | 典型例题 | 
| ----- | ----- | ----- | ----- | ----- | 
| **子集/组合（无重不可复选）** | `i = start` | `i + 1` | 无需去重（组合可加剩余数量剪枝） | 78、77 | 
| **子集/组合（有重不可复选）** | `i = start` | `i + 1` | 先 `sort`；`i > start && nums[i] == nums[i-1]` | 90、40 | 
| **子集/组合（无重可复选）** | `i = start` | `i` | 需加 `sum > target` 终止条件 | 39 | 
| **排列（无重不可复选）** | `i = 0` | 传 `used` 数组 | 跳过 `used[i] == true` | 46 | 
| **排列（有重不可复选）** | `i = 0` | 传 `used` 数组 | 先 `sort`；`i > 0 && nums[i] == nums[i-1] && !used[i-1]` | 47 | 
| **多集合组合 / 括号生成** | 按集合或左右分支 | `index + 1` 或余量 `- 1` | 括号需满足剩余 `left <= right` | 17、22 | 
| **字符串分割（回文 / IP）** | `i = startIndex` | `i + 1` | 判断子串 `s[startIndex..i]` 合法（回文/前导0/≤255） | 131、93 | 
| **棋盘与网格（找所有解 vs 找一解）** | 逐行 / 一维 / 四方向 | `row+1` / `index+1` / 邻格 | 网格需原地标记 `'#'` 防重；找一解时找到即 `return true` | 51、52、37、79 | 