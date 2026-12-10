# 算法学习笔记：二维网格 DFS 岛屿系列专题（C++）

本笔记系统梳理了 LeetCode 中 **3 道经典二维网格 DFS（深度优先搜索）岛屿类代表题**（200、695、1254），提炼出**网格 FloodFill（淹没法）标准模板**及**边界预处理技巧**。

---

## 一、 二维网格 DFS 核心模板（FloodFill 淹没法）

### 1. 核心思维
* **问题本质**：求解二维网格中**四方向（上下左右）连通分量**的个数或大小。因为只关心连通性、不比较路径代价值，每个陆地格子只需访问**一次**，时间复杂度严格为 $O(m \cdot n)$。
* **原地修改防重（淹没技巧）**：访问到陆地格子 `(i, j)` 时，直接将其修改为海水（如 `'1' -> '0'` 或 `1 -> 0`），既省去了额外开 `visited[m][n]` 二维数组的空间开销，又避免了死循环。

### 2. 通用代码框架
```cpp
int m, n;
void dfs(vector<vector<int>>& grid, int i, int j) {
    // 1. 越界检查
    if (i < 0 || j < 0 || i >= m || j >= n) {
        return;
    }
    // 2. 非目标格子（已经是海水或已访问）直接返回
    if (grid[i][j] == 0) {
        return;
    }
    // 3. 原地淹没，标记为已访问
    grid[i][j] = 0;

    // 4. 向四个方向递归扩散
    dfs(grid, i - 1, j); // 上
    dfs(grid, i + 1, j); // 下
    dfs(grid, i, j - 1); // 左
    dfs(grid, i, j + 1); // 右
}
```

---

## 二、 经典例题详解（200、695、1254）

### 1. [LeetCode 200] 岛屿数量（标准连通分量计数）
* **题意**：给你一个由 `'1'`（陆地）和 `'0'`（水）组成的二维网格，请你计算网格中岛屿的数量。岛屿总是被水包围，并且每座岛屿只能由水平方向和/或竖直方向上相邻的陆地连接形成（假设网格四条边均被水包围）。
* **思路**：
  * 双重循环遍历网格中的每一个格子。
  * 每当遇到一块尚未访问的陆地 `grid[i][j] == '1'`，说明发现了一座新岛屿，计数器 `res++`，并立即调用 `dfs(grid, i, j)` 将整座岛屿的所有相连陆地全部“淹没”成 `'0'`，防止后续重复计数。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int res = 0;
        int m = grid.size(), n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    res++;
                    dfs(grid, i, j);
                }
            }
        }
        return res;
    }
    void dfs(vector<vector<char>>& grid, int i, int j) {
        int m = grid.size(), n = grid[0].size();
        if (i < 0 || j < 0 || i >= m || j >= n) {
            // 超出索引边界
            return;
        }
        if (grid[i][j] == '0') {
            return;
        }
        // 进入当前节点 (i, j)，原地淹没防重
        grid[i][j] = '0';

        dfs(grid, i - 1, j); // 上
        dfs(grid, i + 1, j); // 下
        dfs(grid, i, j - 1); // 左
        dfs(grid, i, j + 1); // 右
    }
};
```

---

### 2. [LeetCode 695] 岛屿的最大面积（连通分量大小统计）
* **题意**：给你一个大小为 $m \times n$ 的二进制矩阵 `grid`，其中 `1` 代表陆地、`0` 代表水域。岛屿的面积是岛上值为 `1` 的单元格的数目。计算并返回 `grid` 中最大的岛屿面积；如果没有岛屿，则返回 `0`。
* **思路**：
  * 与 200 题结构完全一致，区别在于每次触发 `dfs` 时需要统计该连通分量包含的格子总数。
  * 通过引用传参 `int& area`（或让 `dfs` 返回 `int` 面积值），每淹没一个合法陆地格子就执行 `area++`，单次 `dfs` 结束后用 `res = max(res, cur)` 更新最大面积。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m, n;
public:
    int maxAreaOfIsland(vector<vector<int>>& grid) {
        m = grid.size(), n = grid[0].size();
        int res = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int cur = 0;
                    dfs(grid, i, j, cur);
                    res = max(res, cur);
                }
            }
        }
        return res;
    }
    void dfs(vector<vector<int>>& grid, int i, int j, int& area) {
        if (i < 0 || j < 0 || i >= m || j >= n) {
            return;
        }
        if (grid[i][j] == 0) {
            return;
        }
        grid[i][j] = 0;
        area++;
        dfs(grid, i - 1, j, area);
        dfs(grid, i + 1, j, area);
        dfs(grid, i, j + 1, area);
        dfs(grid, i, j - 1, area);
    }
};
```

---

### 3. [LeetCode 1254] 封闭岛屿的数目（边界反向淹没技巧）
* **题意**：二维矩阵 `grid` 由 `0`（土地）和 `1`（水）组成。岛是由最大的 4 个方向连通的 `0` 组成的群，**封闭岛**是一个**完全由 `1` 包围**（左、上、右、下）的岛（即**不能接触矩阵的四条最外侧边界**）。请返回封闭岛屿的数目。
* **思路**：
  * **注意数值定义反转**：本题中 **`0` 是陆地，`1` 是水**（与 200、695 相反）。
  * **核心技巧（边界先行淹没）**：凡是与矩阵最外圈（第 `0` 行、第 `m-1` 行、第 `0` 列、第 `n-1` 列）相连的陆地，一定不是封闭岛屿。先从四条边界上的所有 `0` 出发调用 `dfs` 将它们全部淹没成 `1`；之后网格中剩下的所有 `0` 连通块就全都是合法的封闭岛屿，直接套用 200 题模板计数即可。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
    int m, n;
public:
    int closedIsland(vector<vector<int>>& grid) {
        m = grid.size(), n = grid[0].size();
        int res = 0;
        // 1. 先把左右两条边界靠边的陆地全部淹没
        for (int i = 0; i < m; i++) {
            dfs(grid, i, 0);
            dfs(grid, i, n - 1);
        }
        // 2. 再把上下两条边界靠边的陆地全部淹没
        for (int j = 0; j < n; j++) {
            dfs(grid, 0, j);
            dfs(grid, m - 1, j);
        }
        // 3. 此时剩下的陆地全部不靠边，直接统计连通分量个数
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    res++;
                    dfs(grid, i, j);
                }
            }
        }
        return res;
    }
    void dfs(vector<vector<int>>& grid, int i, int j) {
        if (i < 0 || j < 0 || i >= m || j >= n) {
            return;
        }
        if (grid[i][j] == 1) {
            return;
        }
        grid[i][j] = 1;
        
        dfs(grid, i - 1, j);
        dfs(grid, i + 1, j);
        dfs(grid, i, j + 1);
        dfs(grid, i, j - 1);
    }
};
```

---

## 三、 岛屿系列变体速查对比

| 题目编号 | 陆地 / 海水标记 | 核心目标 | 关键处理技巧 |
| :--- | :--- | :--- | :--- |
| **LeetCode 200** | `'1'` 陆地 / `'0'` 海水 | 统计岛屿总个数 | 遍历网格，每遇 `'1'` 则 `res++` 并 DFS 淹没整座岛 |
| **LeetCode 695** | `1` 陆地 / `0` 海水 | 求最大岛屿面积 | DFS 过程中累加访问格子数，维护全局最大值 `max` |
| **LeetCode 1254** | `0` 陆地 / `1` 海水 | 统计不靠边的封闭岛数量 | **先遍历四条最外侧边界**淹没靠边陆地，再统计内部剩余连通块 |