# 算法学习笔记：图论全套高频题型与万能模板

本笔记系统梳理了 LeetCode 中 **9 道图论核心代表题**（797、133、207、210、785、990、1202、2076、1584），涵盖了**图遍历与克隆、有向图判环与拓扑排序（DFS + Kahn 算法）、二分图染色、并查集（Union-Find）**以及**最小生成树（Kruskal & Prim）**五大高频模块。

## 一、 图论五大核心算法模板

### 模板 1：有向图 DFS 路径与判环模板（`visited` + `path` 双数组）

* **适用场景**：判断有向图是否有环（207 课程表），或通过后序遍历逆序求拓扑排序（210 题 DFS 解法）。
* **核心区别**：
  * **`visited`**：永久备忘录，记录已经彻底排查过、确认无环的节点，用于避免重复搜索（剪枝）。
  * **`path`**：当前这一趟递归栈上的路径记录，用于抓环；离开节点时必须回溯置 `false`。
* **核心模板**：

```cpp
vector<bool> visited(n, false), path(n, false);

bool hasCycle(vector<vector<int>>& graph, int cur) {
    if (path[cur]) return true;     // 1. 必须先判 path：首尾相接，抓到环！
    if (visited[cur]) return false; // 2. 再判 visited：历史已排查安全，直接跳过

    path[cur] = true;
    visited[cur] = true;
    for (int next : graph[cur]) {
        if (hasCycle(graph, next)) return true;
    }
    path[cur] = false; // 后序回溯：移出当前路径
    return false;
}
```

### 模板 2：拓扑排序 Kahn 算法模板（BFS + 入度表，最优雅首选）

* **适用场景**：有向无环图（DAG）的任务调度顺序、依赖关系解析，同时天然具备**判环能力**（若最终收集到的节点数 `< n`，说明存在环，无法完成拓扑排序）。
* **核心模板**：

```cpp
vector<int> kahnTopoSort(int n, vector<vector<int>>& edges) {
    vector<vector<int>> graph(n);
    vector<int> indegree(n, 0);
    for (const auto& e : edges) {
        int from = e[1], to = e[0];
        graph[from].push_back(to);
        indegree[to]++;
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) q.push(i); // 所有入度为 0 的起点入队
    }

    vector<int> res;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        res.push_back(cur);
        for (int next : graph[cur]) {
            if (--indegree[next] == 0) { // 剥掉前置依赖，入度归零则解锁入队
                q.push(next);
            }
        }
    }
    return res.size() == n ? res : vector<int>(); // 数量不足 n 说明图中有环
}
```

### 模板 3：二分图染色模板（DFS / BFS 双色交替）

* **适用场景**：判断无向图能否划分为两个互不相邻的集合（785 题、886 可能的二分法）。
* **核心模板**：用 `1` 和 `-1` 代表两种颜色，`0` 代表未染色；**注意图可能不连通，外层必须遍历所有节点**。

```cpp
vector<int> color(n, 0); // 0:未染色, 1:红, -1:蓝
bool ok = true;

void traverse(vector<vector<int>>& graph, int u, int c) {
    if (color[u] != 0) {
        if (color[u] != c) ok = false; // 颜色冲突，不是二分图
        return;
    }
    color[u] = c;
    for (int v : graph[u]) {
        traverse(graph, v, -c); // 相邻节点染相反颜色
    }
}
```

### 模板 4：并查集（Union-Find 路径压缩版）

* **适用场景**：动态连通性判断、等价类合并、无向图判环（990、1202、2076、Kruskal 算法）。
* **核心模板**：

```cpp
struct UnionFind {
    vector<int> parent;
    UnionFind(int n) : parent(n) {
        iota(parent.begin(), parent.end(), 0); // 初始化 parent[i] = i
    }
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // 路径压缩，查询均摊 O(1)
        }
        return parent[x];
    }
    bool unite(int x, int y) {
        int rootX = find(x), rootY = find(y);
        if (rootX == rootY) return false; // 原本就在同一集合（若加边则会成环）
        parent[rootX] = rootY;
        return true;
    }
};
```

### 模板 5：最小生成树（Kruskal 边贪心 vs Prim 点贪心）

* **Kruskal（加边法 + 并查集）**：把所有边按权值从小到大排序，依次取出最小边，若两端点不连通（`find(u) != find(v)`）则合并并累加权值，直到凑够 $N-1$ 条边。适合**稀疏图**。
* **Prim（加点法 + `minDist` 数组）**：每次从未入树的节点中挑一个距离当前生成树最近的节点 `u` 加入树中，并用 `u` 更新其余未入树节点到树的最小距离。适合**稠密图（如完全图）**。

## 二、 模块一：图遍历、克隆与环检测 / 拓扑排序（797、133、207、210）

### 1. [LeetCode 797] 所有可能的路径（有向无环图 DFS）

* **思路**：由于题目保证是有向无环图（DAG），遍历过程中不会走回头路，**不需要 `visited` 数组**，直接用回溯模板记录路径，到达 `n - 1` 时收集答案。
* **完整代码**：

```cpp
class Solution {
    vector<vector<int>> res;
    vector<int> path;

    void dfs(vector<vector<int>>& graph, int s) {
        if (s == graph.size() - 1) {
            res.push_back(path);
            return;
        }
        for (int v : graph[s]) {
            path.push_back(v); // 做选择
            dfs(graph, v);
            path.pop_back();   // 撤销选择
        }
    }
public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        path.push_back(0); // 起点预先放入路径
        dfs(graph, 0);
        return res;
    }
};
```

### 2. [LeetCode 133] 克隆图（BFS + 哈希映射防死循环）

* **思路**：无向图存在环，必须用 `unordered_map<Node*, Node*>` 兼任**节点映射表**和 **`visited` 判重集合**。首次遇到邻居节点时才克隆并入队，随后建立克隆节点之间的邻接边。
* **完整代码**：

```cpp
class Solution {
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        unordered_map<Node*, Node*> mp; // <原节点, 克隆节点>
        mp[node] = new Node(node->val);

        queue<Node*> q;
        q.push(node);

        while (!q.empty()) {
            Node* cur = q.front();
            q.pop();
            for (Node* neighbor : cur->neighbors) {
                if (!mp.count(neighbor)) {
                    mp[neighbor] = new Node(neighbor->val);
                    q.push(neighbor);
                }
                mp[cur]->neighbors.push_back(mp[neighbor]);
            }
        }
        return mp[node];
    }
};
```

### 3. [LeetCode 207] 课程表（有向图判环核心题）

* **思路**：把课程依赖转化为有向边 `from -> to`，能否修完所有课程等价于**图中是否存在环**。严格使用 `path`（当前路径抓环）和 `visited`（全局剪枝）双数组进行 DFS（也可用 210 题的 Kahn 入度表判断 `res.size() == numCourses`）。
* **完整代码**：

```cpp
class Solution {
    vector<bool> path;    // 当前 DFS 递归栈路径（用于抓环，回溯需擦除）
    vector<bool> visited; // 全局已排查安全节点（用于剪枝）

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        for (const auto& p : prerequisites) {
            graph[p[1]].push_back(p[0]); // p[1] -> p[0]
        }
        path.resize(numCourses, false);
        visited.resize(numCourses, false);

        for (int i = 0; i < numCourses; i++) {
            if (!traverse(graph, i)) return false;
        }
        return true;
    }

    bool traverse(vector<vector<int>>& graph, int cur) {
        if (path[cur]) return false;   // 1. 先判 path：成环！
        if (visited[cur]) return true; // 2. 再判 visited：已安全，剪枝

        path[cur] = true;
        visited[cur] = true;
        for (int v : graph[cur]) {
            if (!traverse(graph, v)) return false;
        }
        path[cur] = false; // 后序回溯
        return true;
    }
};
```

### 4. [LeetCode 210] 课程表 II（拓扑排序 Kahn 算法 & DFS 双解法）

* **思路**：
  * **Kahn 算法（BFS + 入度表，最推荐）**：统计每门课的入度 `indegree`，把所有入度为 `0`（无前置依赖）的课程入队。每次弹出队首课程并加入结果集，同时把它所有后续课程的入度减 `1`，一旦减到 `0` 就入队。最后若 `res.size() == numCourses` 则返回 `res`，否则说明存在循环依赖返回空数组。
  * **DFS 后序遍历逆序**：在 207 题判环的基础上，在**后序位置**（所有后续课程都收集完毕后）把当前节点加入 `ans`，最后 `reverse(ans.begin(), ans.end())` 即为拓扑序。
* **完整代码（Kahn 算法最优解）**：

```cpp
class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph(numCourses);
        vector<int> indegree(numCourses, 0);
        for (const auto& cur : prerequisites) {
            int to = cur[0];
            int from = cur[1];
            graph[from].push_back(to);
            indegree[to]++;
        }

        queue<int> q;
        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> res;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();
            res.push_back(cur);
            for (int v : graph[cur]) {
                indegree[v]--;
                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        return res.size() == numCourses ? res : vector<int>();
    }
};
```

## 三、 模块二：二分图判定（785）

### 5. [LeetCode 785] 判断二分图

* **思路**：二分图等价于“双色问题”——每条边的两个端点颜色必须不同。遍历所有未染色的连通分量，进行 DFS 交替染色（`1` 和 `-1`），若发现邻居已染色且颜色与当前期望冲突，直接返回 `false`。
* **完整代码**：

```cpp
class Solution {
public:
    bool isBipartite(vector<vector<int>>& graph) {
        vector<int> color(graph.size(), 0);
        // 外层循环遍历所有节点，防止图存在多个不连通的独立岛屿
        for (int i = 0; i < graph.size(); i++) {
            if (color[i] == 0) {
                if (!traverse(graph, i, color, 1)) return false;
            }
        }
        return true;
    }

    bool traverse(vector<vector<int>>& graph, int curIndex, vector<int>& color, int curColor) {
        if (color[curIndex] != 0) {
            return color[curIndex] == curColor;
        }
        color[curIndex] = curColor;
        for (int v : graph[curIndex]) {
            if (!traverse(graph, v, color, -curColor)) return false;
        }
        return true;
    }
};
```

## 四、 模块三：并查集（Union-Find）实战（990、1202、2076）

### 6. [LeetCode 990] 等式方程的可满足性

* **思路**：**先处理所有等式 `==`**，用并查集把相等的字母连通起来；**再检查所有不等式 `!=`**，如果发现两个字母居然在同一个连通分量里（`find(u) == find(v)`），产生逻辑矛盾，返回 `false`。
* **完整代码**：

```cpp
class Solution {
    vector<int> parent;
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
public:
    bool equationsPossible(vector<string>& equations) {
        parent.resize(26);
        iota(parent.begin(), parent.end(), 0);
        for (const auto& eq : equations) {
            if (eq[1] == '=') {
                parent[find(eq[3] - 'a')] = find(eq[0] - 'a');
            }
        }
        for (const auto& eq : equations) {
            if (eq[1] == '!') {
                if (find(eq[0] - 'a') == find(eq[3] - 'a')) return false;
            }
        }
        return true;
    }
};
```

### 7. [LeetCode 1202] 交换字符串中的元素（连通分量内部排序）

* **思路**：可交换的下标具有传递性，构成连通分量。同一个连通分量内的字符可以任意排列！因此用并查集把下标分组，收集每组的**下标列表**和**字符列表**，把字符按字典序升序排列后再回填到对应下标。
* **完整代码**：

```cpp
class Solution {
    vector<int> parent;
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& p : pairs) {
            int rx = find(p[0]), ry = find(p[1]);
            if (rx != ry) parent[rx] = ry;
        }

        vector<vector<int>> idxGroup(n);
        vector<string> charGroup(n);
        for (int i = 0; i < n; i++) {
            int root = find(i);
            idxGroup[root].push_back(i);
            charGroup[root].push_back(s[i]);
        }

        for (int i = 0; i < n; i++) {
            if (idxGroup[i].empty()) continue;
            sort(charGroup[i].begin(), charGroup[i].end());
            for (int j = 0; j < idxGroup[i].size(); j++) {
                s[idxGroup[i][j]] = charGroup[i][j];
            }
        }
        return s;
    }
};
```

### 8. [LeetCode 2076] 处理含限制条件的好友请求（试探性合并）

* **思路**：处理每个好友请求 `(u, v)` 时，先查它们的根节点 `rootU` 和 `rootV`。若已在同一集合直接返回 `true`；否则**先不急着合并**，遍历所有限制条件 `(x, y)`，看一旦合并后是否会导致 `x` 和 `y` 连通（即 `{rootX, rootY} == {rootU, rootV}`）。全部通过才真正执行 `parent[rootU] = rootV`。
* **完整代码**：

```cpp
class Solution {
    vector<int> parent;
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        vector<bool> ans;

        for (const auto& req : requests) {
            int rootU = find(req[0]), rootV = find(req[1]);
            if (rootU == rootV) {
                ans.push_back(true);
                continue;
            }
            bool valid = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]), rootY = find(res[1]);
                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    valid = false;
                    break;
                }
            }
            if (valid) {
                parent[rootU] = rootV;
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }
        return ans;
    }
};
```

## 五、 模块四：最小生成树（MST）双解法（1584）

### 9. [LeetCode 1584] 连接所有点的最小费用

* **解法一：Kruskal 算法（生成所有边 + 排序 + 并查集）**

```cpp
class SolutionKruskal {
    struct Edge {
        int u, v, cost;
        bool operator<(const Edge& other) const {
            return cost < other.cost;
        }
    };
    vector<int> parent;
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<Edge> edges;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                int dist = abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]);
                edges.push_back({i, j, dist});
            }
        }
        sort(edges.begin(), edges.end());
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        int res = 0, needEdges = n - 1;
        for (const auto& e : edges) {
            int ru = find(e.u), rv = find(e.v);
            if (ru != rv) {
                res += e.cost;
                parent[ru] = rv;
                if (--needEdges == 0) break; // 凑齐 n-1 条边提前结束
            }
        }
        return res;
    }
};
```

* **解法二：Prim 算法（$O(N^2)$ 无堆稠密图最优解，省去构建 $O(N^2)$ 条边数组的空间）**

```cpp
class SolutionPrim {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        int n = points.size();
        vector<int> minDist(n, INT_MAX); // 各未入树节点到当前生成树的最短距离
        vector<bool> visited(n, false);  // 是否已加入生成树
        int res = 0;
        minDist[0] = 0;

        for (int i = 0; i < n; i++) {
            // 1. 挑选离当前树最近的未访问节点 u
            int u = -1;
            for (int j = 0; j < n; j++) {
                if (!visited[j] && (u == -1 || minDist[j] < minDist[u])) {
                    u = j;
                }
            }
            // 2. 将 u 纳入生成树
            visited[u] = true;
            res += minDist[u];
            // 3. 用 u 松弛更新其他未入树节点到树的距离
            for (int v = 0; v < n; v++) {
                if (!visited[v]) {
                    int dist = abs(points[u][0] - points[v][0]) + abs(points[u][1] - points[v][1]);
                    minDist[v] = min(minDist[v], dist);
                }
            }
        }
        return res;
    }
};
```

## 六、 图论与 C++ 刷题避坑指南

1. **有向图判环 `if (path[cur])` 必须写在 `if (visited[cur])` 前面**：因为进入节点时 `path[cur]` 和 `visited[cur]` 会同时被设为 `true`，如果先判断 `visited[cur]`，遇到环时就会误判为“历史安全节点”而直接放行。
2. **连通分量外层循环不可少**：无论是**二分图染色（785）**还是**课程表判环（207）**，题目给出的图都可能是不连通的多个独立子图，必须写 `for (int i = 0; i < n; i++)` 确保每一个连通分量都被检查到。
3. **稠密图 MST 首选 $O(N^2)$ Prim**：像 1584 题这种任意两点都有边的完全图（边数 $E \approx N^2/2$），不建边直接用 $O(N^2)$ 朴素 Prim 算法，时间和空间效率都远高于 Kruskal。
4. **C++ 范围 `for` 循环防隐形超时**：遍历二维数组 `vector<vector<int>>` 或字符串容器时，**只要元素不是 `int`、`long long`、`char` 等基本类型，无脑写 `for (const auto& x : container)`**，避免每一轮循环发生深拷贝导致超时。