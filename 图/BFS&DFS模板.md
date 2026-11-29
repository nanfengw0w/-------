class Solution {
    vector<vector<int>> res;
    vector<int> path;

    void dfs(vector<vector<int>>& graph, int s) {
        // 1. 终止条件：到达终点，直接拍照返回（不需要单独 pop）
        if (s == graph.size() - 1) {
            res.push_back(path);
            return;
        }

        // 2. 遍历所有可选的下一步
        for (int v : graph[s]) {
            path.push_back(v);  // 做选择：踏入 v
            dfs(graph, v);      // 递归：从 v 继续往下走
            path.pop_back();    // 撤销选择：退回 s，擦掉 v
        }
    }

public:
    vector<vector<int>> allPathsSourceTarget(vector<vector<int>>& graph) {
        path.push_back(0); // 起点 0 预先放进路径
        dfs(graph, 0);
        return res;
    }
};