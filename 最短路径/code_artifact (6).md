# 图论最短路径算法专题笔记（C++）

## 一、 算法全景选型对照表

在算法竞赛（如 CCF CSP）和 LeetCode 中，拿到最短路问题后，优先根据**源点数量**和**边权特征**选择对应算法：

| 算法名称 | 核心定位 | 边权限制 | 时间复杂度 | 典型适用场景 |
| :--- | :--- | :--- | :--- | :--- |
| **标准 BFS** | 单源最短路 | **无权图**（所有边权相同） | $O(V + E)$ | 迷宫最少步数、无权图最短扩散 |
| **0-1 BFS** | 单源最短路 | **边权只有 `0` 和 `1`** | $O(V + E)$ | 免费/付费切换、消除障碍物最少次数 |
| **Dijkstra（堆优化）** | 单源最短路 | **非负权边**（$w \ge 0$） | $O(E \log E)$ | 绝大多数单源最短路、网格瓶颈路、最大概率路径 |
| **Bellman-Ford** | 单源最短路 | **允许负权边**，可检测负环 | $O(V \cdot E)$ | **限制最多经过 $k$ 条边**的最短路（如 K 站中转航班） |
| **Floyd-Warshall** | **多源**最短路（任意两点） | 允许负权边（不能有负环） | $O(V^3)$ | 点数较少（$n \le 300$）、需频繁查询任意两点距离 |

---

## 二、 四大核心算法标准模板

### 1. 堆优化 Dijkstra（含懒删除机制）

* **核心原理**：贪心 + 优先级队列（小根堆）。在非负权图中，每次从堆顶弹出距离最小的节点，其最短路即已彻底确定。
* **为什么需要懒删除（`if (d > distTo[u]) continue;`）**：C++ 的 `std::priority_queue` 不支持直接修改堆内已有元素的值。当同一个节点 `v` 被多次松弛更新时，我们直接将新状态 `{distTo[v], v}` 压入堆中；当旧的、距离更大的记录后续浮到堆顶出队时，通过判断 `d > distTo[u]` 直接丢弃，避免无效扩展。
* **CSP 考场防溢出提示**：若边权较大（如 $10^5 \sim 10^9$），请将 `int` 替换为 `long long`，无穷大设为 `1e18`。

```cpp
#include <bits/stdc++.h>
using namespace std;

// adj[u] 存储 {邻接点 v, 边权 w}
vector<int> dijkstra(int n, int start, vector<vector<pair<int, int>>>& adj) {
    vector<int> distTo(n, INT_MAX);
    distTo[start] = 0;
    // 小根堆：按 {当前路径总权重, 节点编号} 排序
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        // 懒删除：如果队首距离已经劣于已知最短路，跳过旧状态
        if (d > distTo[u]) continue;

        for (auto [v, w] : adj[u]) {
            if (distTo[u] + w < distTo[v]) {
                distTo[v] = distTo[u] + w;
                pq.push({distTo[v], v});
            }
        }
    }
    return distTo;
}
```

---

### 2. 0-1 BFS（双端队列优化）

* **核心原理**：当图中边权**仅有 `0` 和 `1`** 时，不需要使用 $O(\log E)$ 的优先队列维护单调性。使用双端队列 `deque`：
  * 走 `0` 权边时，新状态距离不变，直接 `push_front(v)` 放到队首优先扩展；
  * 走 `1` 权边时，新状态距离 $+1$，执行 `push_back(v)` 放到队尾延后扩展。
* **复杂度**：时间复杂度严格线性 $O(V + E)$。

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<int> zeroOneBfs(int n, int start, vector<vector<pair<int, int>>>& adj) {
    vector<int> dist(n, INT_MAX);
    deque<int> dq;
    dist[start] = 0;
    dq.push_front(start);

    while (!dq.empty()) {
        int u = dq.front();
        dq.pop_front();
        for (auto [v, w] : adj[u]) { // w 只能是 0 或 1
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                if (w == 0) dq.push_front(v); // 0 权边放队首，优先扩展
                else dq.push_back(v);        // 1 权边放队尾，延后扩展
            }
        }
    }
    return dist;
}
```

---

### 3. Bellman-Ford（带边数限制 $k$ 与快照备份）

* **核心原理**：本质是按“经过的边数”做滚动数组动态规划。外层循环执行 $k + 1$ 轮，第 $i$ 轮结束时求出从 `src` 出发**最多经过 $i + 1$ 条边**（即最多 $i$ 次中转）到达各点的最短距离。
* **为什么必须备份 `vector<int> backup = dist;`**：防止在同一轮遍历所有边的过程中，先更新的 `dist[u]` 紧接着被后续边 `u -> v` 读取并继续扩散，导致单轮内“串联走多条边”突破边数限制。

```cpp
#include <bits/stdc++.h>
using namespace std;

int bellmanFord(int n, vector<vector<int>>& edges, int src, int dst, int k) {
    vector<int> dist(n, 1e9);
    dist[src] = 0;
    for (int i = 0; i <= k; i++) {
        vector<int> backup = dist; // 必须备份，保证本轮最多只多走 1 条边
        for (auto& e : edges) {
            int u = e[0], v = e[1], w = e[2];
            if (backup[u] < 1e9 && backup[u] + w < dist[v]) {
                dist[v] = backup[u] + w;
            }
        }
    }
    return dist[dst] == 1e9 ? -1 : dist[dst];
}
```

---

### 4. Floyd-Warshall（多源最短路）

* **核心原理**：动态规划（插点法），适用于点数 $n \le 300$ 的稠密图或需要查询任意两点间最短距离的场景。
* **关键注意**：中转点 `k` **必须放在最外层循环**；注意防溢出（若无边初始化为 `1e9`，相加不会超过 `INT_MAX`；若用 `INT_MAX` 需先判无穷）。

```cpp
#include <bits/stdc++.h>
using namespace std;

// dist[i][j] 初始化为邻接矩阵（无边设为 1e9，dist[i][i] = 0）
void floyd(int n, vector<vector<int>>& dist) {
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] < 1e9 && dist[k][j] < 1e9) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}
```

---

## 三、 LeetCode 实战题解与变形应用

### 1. LeetCode 743. 网络延迟时间（标准有向单源最短路）

* **题意概括**：有 `n` 个节点（编号 `1` 到 `n`）和若干有向带权边 `times[i] = (u, v, w)`，从起点 `k` 发出信号，求所有节点收到信号的最短时间（即从 `k` 到所有节点最短路中的最大值）；若有节点不可达，返回 `-1`。
* **解题要点**：
  1. 节点编号从 `1` 开始，数组统一开 `n + 1`，最后遍历 `i = 1 .. n` 统计最大值（跳过下标 `0`）。
  2. 有向图只加单向边 `adj[u].push_back({v, w})`。

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);
        for (auto& cur : times) {
            adj[cur[0]].push_back({cur[1], cur[2]});
        }
        vector<int> distTo(n + 1, INT_MAX);
        distTo[k] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, k});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d > distTo[u]) continue;
            for (auto [v, w] : adj[u]) {
                if (distTo[v] > w + distTo[u]) {
                    distTo[v] = distTo[u] + w;
                    pq.push({distTo[v], v});
                }
            }
        }

        int res = 0;
        for (int i = 1; i <= n; i++) {
            if (distTo[i] == INT_MAX) return -1;
            res = max(res, distTo[i]);
        }
        return res;
    }
};
```

---

### 2. LeetCode 1631. 最小体力消耗路径（二维网格 + 瓶颈路变形）

* **题意概括**：给定 $m \times n$ 高度矩阵 `heights`，可上下左右四方向移动，路径代价定义为**路径上相邻格子高度差绝对值的最大值**，求从 `(0, 0)` 到 `(m - 1, n - 1)` 的最小代价。
* **解题要点**：
  1. 四方向移动存在环，不可直接递推 DP 或暴力 DFS；将每个格子 `(x, y)` 视为图节点，四方向相邻格子连无向边。
  2. 路径长度从“边权累加 `d + w`”变为“路径最大边权 `max(d, w)`”，仍满足单调非减性，直接套用小根堆 Dijkstra 模板，首次弹出终点 `(m - 1, n - 1)` 时直接返回 `d`。

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int m = heights.size(), n = heights[0].size();
        vector<vector<int>> distTo(m, vector<int>(n, INT_MAX));
        distTo[0][0] = 0;
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
        pq.push({0, 0, 0});

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, 1}, {0, -1}};
        while (!pq.empty()) {
            auto [d, x, y] = pq.top();
            pq.pop();
            if (d > distTo[x][y]) continue;
            if (x == m - 1 && y == n - 1) return d;

            for (auto& dir : dirs) {
                int nx = x + dir[0], ny = y + dir[1];
                if (nx >= 0 && nx < m && ny >= 0 && ny < n) {
                    int nd = max(d, abs(heights[x][y] - heights[nx][ny]));
                    if (nd < distTo[nx][ny]) {
                        distTo[nx][ny] = nd;
                        pq.push({nd, nx, ny});
                    }
                }
            }
        }
        return 0;
    }
};
```

---

### 3. LeetCode 1514. 概率最大的路径（无向图 + 大根堆乘积变形）

* **题意概括**：给定 $n$ 个节点的无向图，每条边有成功概率 $w \in [0, 1]$，求从 `start_node` 到 `end_node` 成功概率最大的路径（路径概率为各边概率之积），不可达返回 `0`。
* **解题要点**：
  1. 每多走一条边（乘以 $\le 1$ 的概率），总概率单调非增，满足 Dijkstra 贪心前提。
  2. 将小根堆改为**大根堆**（`less<>`），起点概率初始化为 `1`，其余点初始化为 `0`，松弛条件改为 `distTo[v] < w * distTo[u]`，懒删除判断改为 `if (d < distTo[u]) continue;`。

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double maxProbability(int n, vector<vector<int>>& edges, vector<double>& succProb, int start_node, int end_node) {
        vector<vector<pair<int, double>>> adj(n + 1);
        for (int i = 0; i < edges.size(); i++) {
            adj[edges[i][0]].push_back({edges[i][1], succProb[i]});
            adj[edges[i][1]].push_back({edges[i][0], succProb[i]});
        }
        vector<double> distTo(n + 1, 0);
        distTo[start_node] = 1;
        priority_queue<pair<double, int>, vector<pair<double, int>>, less<>> pq;
        pq.push({1, start_node});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            if (d < distTo[u]) continue;
            if (u == end_node) return distTo[u];
            for (auto [v, w] : adj[u]) {
                if (distTo[v] < w * distTo[u]) {
                    distTo[v] = w * distTo[u];
                    pq.push({distTo[v], v});
                }
            }
        }
        return distTo[end_node];
    }
};
```