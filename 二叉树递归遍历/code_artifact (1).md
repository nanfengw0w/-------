# 算法学习笔记：二叉树递归双思维与高频题型总结

本笔记梳理了 LeetCode 中 3 道极其经典的二叉树指针操作题目（**226 翻转二叉树**、**114 二叉树展开为链表**、**116 填充每个节点的下一个右侧节点指针**）。这三道题完美诠释了二叉树解题的两大核心思维模式：**「遍历」思维**与**「分解问题」思维**。

---

## 一、 二叉树递归的两大核心思维模板

做二叉树题目，本质上就是思考：**在每一个节点上，我需要做什么？什么时候做（前/中/后序）？**

### 模板 1：「遍历」思维（自顶向下，外部变量/修改指针）
* **适用场景**：不需要依赖子树的返回值，只需要在遍历到每个节点时执行特定操作（如交换左右孩子、连接相邻节点）。
* **核心模板**：
```cpp
void traverse(TreeNode* root) {
    if (root == nullptr) return;
    
    // 【前序位置】：刚进入节点时操作（如 226 交换左右节点）
    
    traverse(root->left);
    
    // 【中序位置】：左子树处理完，准备去右子树
    
    traverse(root->right);
    
    // 【后序位置】：左右子树都处理完了
}
```

### 模板 2：「分解问题」思维（自底向上，明确递归函数定义）
* **适用场景**：原问题可以拆解为规模更小的子问题，当前节点的逻辑依赖子问题处理完成后的结果（如 114 展平左右子树后再拼接）。
* **核心口诀**：**相信递归函数的定义，不要跳进递归细节里去人肉压栈！**
* **核心模板**：
```cpp
// 明确函数定义：输入 root，返回处理后的结果（或保证 root 及其子树已满足题意）
ReturnType solve(TreeNode* root) {
    if (root == nullptr) return BaseCase;
    
    // 1. 先让左右子树各自完成任务
    auto leftRes = solve(root->left);
    auto rightRes = solve(root->right);
    
    // 2. 【后序位置】利用左右子树的结果，处理当前 root 节点
    // ...
    
    return finalRes;
}
```

---

## 二、 题目深度复盘与完整 AC 代码

### 1. [LeetCode 226] 翻转二叉树（双思维入门基石）
* **核心思路**：把整棵树镜像翻转，等价于把**每一个节点**的左右子节点互换。
* **解法对比**：
  * **思路 A（遍历思维 - 前序）**：走到一个节点，直接 `swap(root->left, root->right)`，再去递归翻转它的左右子树（放在后序位置也可以，但**不能放在中序**，否则左子树会被翻转两次，右子树一次没翻）。
  * **思路 B（分解问题 - 后序）**：定义 `invertTree(root)` 会翻转整棵树并返回根节点。先递归翻转左右子树，再把翻转后的右子树接到左指针，左子树接到右指针。
* **完整代码（两种思路）**：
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

// 思路 A：遍历思维（推荐，最直观）
class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        traverse(root);
        return root;
    }
    void traverse(TreeNode* root) {
        if (root == nullptr) return;
        // 前序位置：交换左右子节点
        swap(root->left, root->right);
        traverse(root->left);
        traverse(root->right);
    }
};

// 思路 B：分解问题思维（修正了原注释中 root=nullptr 少写等号的笔误）
class Solution2 {
public:
    TreeNode* invertTree(TreeNode* root) {
        if (root == nullptr) return nullptr;
        TreeNode* left = invertTree(root->left);
        TreeNode* right = invertTree(root->right);
        // 后序位置：左右子树已各自翻转完成，重新挂载
        root->left = right;
        root->right = left;
        return root;
    }
};
```

---

### 2. [LeetCode 114] 二叉树展开为链表（分解问题经典）
* **核心思路**：题目要求**原地**展开为前序遍历顺序的单链表（用 `right` 指针串联，`left` 置空）。这道题用纯“遍历”思维容易把指针弄丢，最优雅的是**分解问题（后序位置操作）**。
* **步骤拆解**：
  1. **定义函数**：`flatten(root)` 的作用是将以 `root` 为根的树原地拉平为一条右斜链表。
  2. **递归拉平**：先调用 `flatten(root->left)` 和 `flatten(root->right)`，此时左右子树都已经变成两条拉平的链表了。
  3. **后序拼接**：
     * 暂存原本的右链表 `right = root->right`。
     * 把拉平的左链表接到 `root->right` 上，并把 `root->left = nullptr`。
     * 顺着新的 `root->right` 走到链表末端，把暂存的 `right` 接上去。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // 定义：输入节点 root，将以 root 为根的二叉树拉平为一条链表
    void flatten(TreeNode* root) {
        if (root == nullptr) return;

        // 1. 利用定义，把左右子树分别拉平
        flatten(root->left);
        flatten(root->right);

        // 2. 后序位置：左右子树已经被拉平成一条链表，开始拼接
        TreeNode* left = root->left;
        TreeNode* right = root->right;

        // 将左子树作为右子树
        root->left = nullptr;
        root->right = left;

        // 将原先的右子树接到当前右子树的末端
        TreeNode* p = root;
        while (p->right != nullptr) {
            p = p->right;
        }
        p->right = right;
    }
};
```
* **复杂度**：时间复杂度 $O(N)$（每个节点被访问一次，找末端总计也只走一遍右链），空间复杂度 $O(H)$（递归栈深度）。

---

### 3. [LeetCode 116] 填充每个节点的下一个右侧节点指针（一题三解）
* **难点突破**：只遍历单个二叉树节点 `root` 只能把 `root->left->next` 连向 `root->right`，**无法连接跨父节点的相邻节点**（即 `root->right` 连向 `root->next->left`）。
* **三种经典解法对比**：

| 解法 | 核心思想 | 时间复杂度 | 空间复杂度 | 适用范围 |
| :--- | :--- | :---: | :---: | :--- |
| **解法一：三叉树递归** | 把“两个相邻节点”打包成一个递归单元，补全跨父节点的连接 | $O(N)$ | $O(\log N)$ | 仅限**完美二叉树** |
| **解法二：BFS 层序遍历** | 按层入队，每层弹出时直接串联队头元素 | $O(N)$ | $O(N)$ | **任意二叉树**（通解） |
| **解法三：O(1) 指针迭代** | 利用上一层已经建立好的 `next` 指针，像链表一样横向遍历并串联下一层 | $O(N)$ | $O(1)$ | 完美二叉树（最优解） |

* **完整代码（三解合一）**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;
    Node() : val(0), left(NULL), right(NULL), next(NULL) {}
    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}
    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};

// 解法一：抽象成「三叉树」遍历（思维最巧妙）
class Solution {
public:
    Node* connect(Node* root) {
        if (root == nullptr) return nullptr;
        traverse(root->left, root->right);
        return root;
    }
    // 辅助函数：将传入的两个相邻节点连接起来，并递归处理它们产生的三组相邻子节点
    void traverse(Node* a, Node* b) {
        if (a == nullptr || b == nullptr) return;
        
        // 前序位置：连接传入的两个节点
        a->next = b;

        // 连接相同父节点的两个子节点
        traverse(a->left, a->right);
        traverse(b->left, b->right);
        // 连接跨越父节点的两个子节点（核心！）
        traverse(a->right, b->left);
    }
};

// 解法二：BFS 层序遍历（通用模板，LC 117 普通二叉树也能直接过）
class SolutionBFS {
public:
    Node* connect(Node* root) {
        if (!root) return nullptr;
        queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            int sz = q.size();
            for (int i = 0; i < sz; i++) {
                Node* cur = q.front();
                q.pop();
                if (i < sz - 1) cur->next = q.front();
                if (cur->left) q.push(cur->left);
                if (cur->right) q.push(cur->right);
            }
        }
        return root;
    }
};

// 解法三：利用已建好的 next 指针进行 O(1) 空间迭代（进阶最优解）
class SolutionO1 {
public:
    Node* connect(Node* root) {
        if (!root) return nullptr;
        Node* leftmost = root; // 每层最左侧的节点
        while (leftmost->left) { // 只要还有下一层
            Node* cur = leftmost;
            while (cur) {
                // 1. 连接同一个父节点的左右孩子
                cur->left->next = cur->right;
                // 2. 借助当前层的 next 指针，连接跨父节点的孩子
                if (cur->next) {
                    cur->right->next = cur->next->left;
                }
                cur = cur->next; // 当前层横向移动
            }
            leftmost = leftmost->left; // 下一层起点
        }
        return root;
    }
};
```

---

## 三、 刷题总结与避坑提示
1. **写指针前先防断链**：在 114 题修改 `root->right = root->left` 之前，一定要先用临时变量 `TreeNode* right = root->right` 保存右子树，且**千万别忘了 `root->left = nullptr`**，否则会形成环或导致链表结构错误。
2. **中序位置慎做结构修改**：修改树结构（如 226 翻转、114 展开）通常放在**前序**或**后序**位置。放在中序位置时，原本的“右子树”指针可能已经被修改过了，极易引发死循环或漏遍历。
3. **条件判断手误排查**：写判空时注意 `if (root == nullptr)` 的双等号，避免误写成赋值语句 `if (root = nullptr)`。