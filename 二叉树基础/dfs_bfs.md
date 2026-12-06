# 算法学习笔记：二叉树基础框架（DFS 与 BFS 入门三题）

本笔记专门梳理二叉树最核心的两大基础搜索框架——**DFS（深度优先遍历）**与 **BFS（广度优先层序遍历）**，并通过 LeetCode **144、104、111** 三道经典入门题对比它们的应用场景与易错边界。

---

## 一、 二叉树两大基础搜索模板

刷二叉树基础题，本质上就是掌握以下两套万能代码骨架：

### 模板 1：DFS 深度优先遍历框架（递归三序）
* **适用场景**：整棵树的遍历、自顶向下传参、自底向上汇总子树高度/信息。
* **核心模板**：
```cpp
void traversal(TreeNode* cur, vector<int>& res) {
    if (cur == nullptr) return;
    
    // 【前序位置】：刚进入节点时（如 144 前序遍历）
    // res.push_back(cur->val);
    
    traversal(cur->left, res);
    
    // 【中序位置】：左子树遍历完（二叉搜索树中序即升序）
    // res.push_back(cur->val);
    
    traversal(cur->right, res);
    
    // 【后序位置】：左右子树全遍历完（可汇总左右子树返回值，如 104、111）
    // res.push_back(cur->val);
}
```

### 模板 2：BFS 广度优先搜索框架（层序遍历）
* **适用场景**：按层遍历、求树的最大深度、找树的最短路径 / 最小深度（遇到第一个目标节点即可提前返回）。
* **核心模板**：
```cpp
int bfs(TreeNode* root) {
    if (root == nullptr) return 0;
    queue<TreeNode*> qe;
    qe.push(root);
    int deep = 0;

    while (!qe.empty()) {
        int levelSize = qe.size(); // 锁定当前层的节点总数
        deep++;
        for (int i = 0; i < levelSize; i++) {
            TreeNode* cur = qe.front();
            qe.pop();

            // 【层内处理逻辑】：如判断是否到达叶子节点
            
            if (cur->left != nullptr) qe.push(cur->left);
            if (cur->right != nullptr) qe.push(cur->right);
        }
    }
    return deep;
}
```

---

## 二、 三道基础经典题精讲与完整代码

### 1. [LeetCode 144] 二叉树的前序遍历（DFS 递归基石）
* **题目要点**：按照 `根 -> 左 -> 右` 的顺序返回节点值。
* **解题思路**：
  * 套用 DFS 递归模板，在刚进入节点时（前序位置）直接 `res.push_back(cur->val)`，随后依次递归左右子树。
  * **举一反三**：把 `push_back` 挪到中间就是 **94. 中序遍历**，挪到最后就是 **145. 后序遍历**。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> res;
        traversal(root, res);
        return res;
    }

    void traversal(TreeNode* cur, vector<int>& res) {
        if (cur == nullptr) return;
        res.push_back(cur->val);      // 前序位置收集结果
        traversal(cur->left, res);
        traversal(cur->right, res);
    }
};
```

---

### 2. [LeetCode 104] 二叉树的最大深度（DFS 后序 vs BFS 层序）
* **题目要点**：求从根节点到最远叶子节点的最长路径上的节点数。
* **双解法思路**：
  * **解法一（DFS 递归）**：一棵树的最大深度等于左右子树最大深度的较大值加 1，即 $\max(\text{left}, \text{right}) + 1$。空节点返回 `0` 不影响取最大值。
  * **解法二（BFS 层序）**：用队列一层一层往下剥，每剥完一层 `deep++`，队列清空时走过的总层数就是最大深度。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

// 解法一：DFS 递归（代码极简）
class SolutionDFS {
public:
    int maxDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        return max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }
};

// 解法二：BFS 层序遍历
class SolutionBFS {
public:
    int maxDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        int deep = 0;
        queue<TreeNode*> qe;
        qe.push(root);
        while (!qe.empty()) {
            int levelSize = qe.size();
            for (int i = 0; i < levelSize; i++) {
                auto cur = qe.front();
                qe.pop();
                if (cur->left != nullptr) qe.push(cur->left);
                if (cur->right != nullptr) qe.push(cur->right);
            }
            deep++; // 完整遍历完一层，深度 +1
        }
        return deep;
    }
};
```

---

### 3. [LeetCode 111] 二叉树的最小深度（高频易错对比！）
* **题目要点**：求从根节点到**最近叶子节点**的最短路径上的节点数量。
* **核心易错点（DFS 坑点）**：
  * **叶子节点的严格定义**：`cur->left == nullptr && cur->right == nullptr`。
  * 不能直接把 104 题的 `max` 改成 `min`！因为当一个节点**只有左子树或只有右子树**时，空的那一侧会返回 `0`，导致误把单边非叶子节点当成终点（例如链表形状的树 `1 -> 2`，最小深度是 `2` 而不是 `1`）。
  * 因此 DFS 必须特判：**若左空，则只能递归右子树 + 1；若右空，则只能递归左子树 + 1**。
* **BFS 的天然优势**：
  * BFS 是按层齐头并进向下搜索的，**第一次遇到左右孩子都为空的叶子节点时，当前的层数 `deep` 必然是全局最小深度**，直接 `return deep` 提前剪枝，无需遍历整棵树！
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

// 解法一：DFS 递归（注意单侧为空的特判）
class SolutionDFS {
public:
    int minDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        if (root->left == nullptr) return minDepth(root->right) + 1;
        if (root->right == nullptr) return minDepth(root->left) + 1;
        return min(minDepth(root->left), minDepth(root->right)) + 1;
    }
};

// 解法二：BFS 层序遍历（求最短路径的首选策略，支持提前返回）
class SolutionBFS {
public:
    int minDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        int deep = 0;
        queue<TreeNode*> qe;
        qe.push(root);
        while (!qe.empty()) {
            deep++; // 进入新的一层，层数先 +1
            int levelSize = qe.size();
            for (int i = 0; i < levelSize; i++) {
                auto cur = qe.front();
                qe.pop();
                // 首次遇到真正的叶子节点，直接返回
                if (cur->left == nullptr && cur->right == nullptr) {
                    return deep;
                }
                if (cur->left != nullptr) qe.push(cur->left);
                if (cur->right != nullptr) qe.push(cur->right);
            }
        }
        return deep;
    }
};
```

---

## 三、 核心对比与选型口诀

| 对比维度 | DFS（深度优先递归） | BFS（广度优先层序） |
| :--- | :--- | :--- |
| **空间复杂度** | $O(H)$（$H$ 为树高，最坏退化为链表 $O(N)$） | $O(W)$（$W$ 为树的最大宽度，满二叉树底层约为 $O(N/2)$） |
| **最擅长场景** | **最大深度**、遍历所有路径、树形 DP | **最小深度**、**最短路径**、按层输出 |
| **104 vs 111 区别** | `maxDepth` 空节点返回 0 即可；`minDepth` 必须特判单侧为空 | 两者模板几乎一模一样，`minDepth` 多一句叶子节点 `return deep` |

> **记忆口诀**：求最**深**用 **DFS**（一条路走到黑），求最**浅/最短**用 **BFS**（层层扩散，见好就收）。