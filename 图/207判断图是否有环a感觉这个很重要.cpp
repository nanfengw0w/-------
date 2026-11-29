#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<bool> path;    // 记录当前这一趟 DFS 正在走的路径（用于抓环，出门需回溯擦除）
    vector<bool> visited; // 永久备忘录：记录已彻底排查过、确认下游无环的节点（用于剪枝去重）

public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> graph = build(prerequisites, numCourses);
        path.resize(numCourses, false);
        visited.resize(numCourses, false);

        // 图可能不连通，以每个未检查过的节点为起点依次深搜
        for (int i = 0; i < numCourses; i++) {
            if (!traverse(graph, i))
                return false;
        }
        return true;
    }

    // 建图：prerequisites[i] = [to, from]，表示修完 from 才能修 to（有向边 from -> to）
    vector<vector<int>> build(vector<vector<int>>& prerequisites, int n) {
        vector<vector<int>> graph(n, vector<int>());
        for (int i = 0; i < prerequisites.size(); i++) {
            int from = prerequisites[i][1];
            int to = prerequisites[i][0];
            graph[from].push_back(to);
        }
        return graph;
    }

    // 返回值：从 cur 出发的所有依赖路径是否均无环（true = 安全，false = 有环）
    bool traverse(vector<vector<int>>& graph, int cur) {
        // 1. 必须先判 path：如果 cur 就在当前递归路径上，说明首尾相接成环
        if (path[cur])
            return false;

        // 2. 再判 visited：如果历史上已经完整走完过 cur 且没发现环，直接剪枝跳过
        if (visited[cur])
            return true;

        // 前序位置：进入节点，加入当前路径并记录已访问
        path[cur] = true;
        visited[cur] = true;

        // 递归探索所有后续课程
        for (int v : graph[cur]) {
            if (!traverse(graph, v))
                return false;
        }

        // 后序位置（回溯）：cur 的所有下游分支均已排查安全，将其移出当前路径
        path[cur] = false;
        return true;
    }
};