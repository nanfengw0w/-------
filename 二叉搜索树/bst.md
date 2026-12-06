# 算法学习笔记：二叉搜索树（BST）全套高频题型与万能模板

本笔记系统梳理了 LeetCode 中 **9 道二叉搜索树（BST）核心代表题**（700、701、450、98、230、538、108、96、95），涵盖 **BST 增删查框架**、**中序遍历有序性（及反向中序）** 以及 **区间构造 / 卡特兰数 DP** 三大核心模块。

---

## 一、 BST 三大核心思维与通用模板

### 1. BST 的基本性质
* 对于任意节点 `root`：**左子树所有节点值 < `root->val` < 右子树所有节点值**（严格小于/大于，注意是**整棵子树**而不仅是左右孩子）。
* **核心推论**：**BST 的中序遍历（左 -> 根 -> 右）是严格单调递增序列**；反向中序遍历（右 -> 根 -> 左）是严格单调递减序列。

### 模板 1：BST 增删查通用框架（利用大小关系剪枝）
```cpp
TreeNode* bstFramework(TreeNode* root, int target) {
    if (root == nullptr) {
        // 查找返回 nullptr；插入返回 new TreeNode(target)
        return nullptr;
    }
    if (root->val == target) {
        // 找到目标节点，执行对应操作（返回、删除重构等）
    } else if (root->val > target) {
        // 目标在左子树，修改结构时记得用 root->left 接住返回值
        root->left = bstFramework(root->left, target);
    } else {
        // 目标在右子树
        root->right = bstFramework(root->right, target);
    }
    return root;
}
```

### 模板 2：合法性验证（传递上下界约束）
* **误区**：只判断 `root->left->val < root->val < root->right->val` 是错的（可能出现右子树的左孙子比根节点还小）。
* **正解**：把祖先节点的 `min` 和 `max` 指针作为参数向下传递，约束整棵子树的取值区间 `(min, max)`。
```cpp
bool isValid(TreeNode* cur, TreeNode* minNode, TreeNode* maxNode) {
    if (cur == nullptr) return true;
    if (minNode != nullptr && cur->val <= minNode->val) return false;
    if (maxNode != nullptr && cur->val >= maxNode->val) return false;
    return isValid(cur->left, minNode, cur) && isValid(cur->right, cur, maxNode);
}
```

### 模板 3：区间分治构造 BST（枚举根节点）
* 给定有序区间 `[start, end]`，枚举每个值 `i` 作为根节点，左区间 `[start, i-1]` 构成左子树，右区间 `[i+1, end]` 构成右子树。

---

## 二、 模块一：BST 基础增删查（700、701、450）

### 1. [LeetCode 700] 二叉搜索树中的搜索
* **思路**：类比二分查找，根据 `root->val` 与 `val` 的大小关系决定往左走还是往右走。
* **完整代码**：
```cpp
class Solution {
public:
    TreeNode* searchBST(TreeNode* root, int val) {
        if (root == nullptr) return nullptr;
        if (root->val == val) return root;
        if (root->val > val) return searchBST(root->left, val);
        return searchBST(root->right, val);
    }
};
```

### 2. [LeetCode 701] 二叉搜索树中的插入操作
* **思路**：不需要复杂调整平衡，顺着大小关系一路找到空位置（`nullptr`），直接 `new TreeNode(val)` 返回并挂载到父节点指针上即可。
* **完整代码**：
```cpp
class Solution {
public:
    TreeNode* insertIntoBST(TreeNode* root, int val) {
        if (root == nullptr) return new TreeNode(val);
        if (root->val > val)
            root->left = insertIntoBST(root->left, val);
        else
            root->right = insertIntoBST(root->right, val);
        return root;
    }
};
```

### 3. [LeetCode 450] 删除二叉搜索树中的节点（高频重点！）
* **思路**：找到目标节点 `root->val == key` 后，分三种情况处理：
  1. **左子树为空**：直接返回 `right` 顶替位置。
  2. **右子树为空**：直接返回 `left` 顶替位置。
  3. **左右子树都不为空**：由于左子树所有节点都小于右子树最小节点（右子树最左下角的节点），可以直接把整棵 `left` 挂到 `right` 最左下角节点的 `left` 指针上，然后返回 `right`（也可以用右子树最小节点替换值后删掉那个最小节点）。
* **完整代码**：
```cpp
class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if (root == nullptr) return nullptr;
        if (root->val == key) {
            TreeNode* left = root->left;
            TreeNode* right = root->right;
            delete root;
            if (left == nullptr) return right;
            if (right == nullptr) return left;

            // 找到右子树的最左节点，把原左子树接上去
            TreeNode* cur = right;
            while (cur->left != nullptr) {
                cur = cur->left;
            }
            cur->left = left;
            return right;
        } else if (root->val < key) {
            root->right = deleteNode(root->right, key);
        } else {
            root->left = deleteNode(root->left, key);
        }
        return root;
    }
};
```

---

## 三、 模块二：BST 有序性与中序遍历变形（98、230、538）

### 4. [LeetCode 98] 验证二叉搜索树
* **思路**：利用上下界传递模板，递归校验左子树所有值在 `(min, cur)` 之间，右子树所有值在 `(cur, max)` 之间。直接传 `TreeNode*` 指针可以完美避开 `INT_MIN` / `INT_MAX` 边界溢出问题。
* **完整代码**：
```cpp
class Solution {
public:
    bool traversal(TreeNode* cur, TreeNode* minNode, TreeNode* maxNode) {
        if (cur == nullptr) return true;
        if (minNode != nullptr && cur->val <= minNode->val) return false;
        if (maxNode != nullptr && cur->val >= maxNode->val) return false;
        return traversal(cur->left, minNode, cur) && traversal(cur->right, cur, maxNode);
    }
    bool isValidBST(TreeNode* root) {
        return traversal(root, nullptr, nullptr);
    }
};
```

### 5. [LeetCode 230] 二叉搜索树中第 K 小的元素
* **思路**：BST 的中序遍历就是升序序列，第 `k` 个访问到的节点就是第 `k` 小的元素。使用**迭代栈模拟中序遍历**，找到第 `k` 个节点时可以直接提前结束，无需遍历整棵树。
* **完整代码（栈迭代中序）**：
```cpp
class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        while (root != nullptr || !st.empty()) {
            while (root != nullptr) {
                st.push(root);
                root = root->left;
            }
            root = st.top();
            st.pop();
            if (--k == 0) return root->val;
            root = root->right;
        }
        return -1;
    }
};
```

### 6. [LeetCode 538] 把二叉搜索树转换为累加树
* **思路**：题目要求每个节点的新值等于原树中**大于或等于** `node.val` 的值之和。只要把中序遍历反过来（**右 -> 根 -> 左**），访问顺序就是从大到小降序，用一个累加变量 `sum` 一路累加并覆盖节点值即可。
* **完整代码**：
```cpp
class Solution {
public:
    void build(TreeNode* root, int& sum) {
        if (root == nullptr) return;
        build(root->right, sum); // 先遍历更大的右子树
        sum += root->val;
        root->val = sum;         // 更新当前节点为后缀累加和
        build(root->left, sum);  // 再遍历更小的左子树
    }
    TreeNode* convertBST(TreeNode* root) {
        int sum = 0;
        build(root, sum);
        return root;
    }
};
```

---

## 四、 模块三：BST 构造与卡特兰数 DP（108、96、95）

### 7. [LeetCode 108] 将有序数组转换为二叉搜索树
* **思路**：要求高度平衡，每次直接取有序数组中间位置 `mid = (start + end) / 2` 作为根节点，左半部分 `[start, mid - 1]` 递归建左子树，右半部分 `[mid + 1, end]` 递归建右子树。
* **完整代码**：
```cpp
class Solution {
public:
    TreeNode* build(vector<int>& nums, int start, int end) {
        if (start > end) return nullptr;
        int mid = start + (end - start) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        root->left = build(nums, start, mid - 1);
        root->right = build(nums, mid + 1, end);
        return root;
    }
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return build(nums, 0, nums.size() - 1);
    }
};
```

### 8. [LeetCode 96] 不同的二叉搜索树（卡特兰数 DP）
* **思路**：`dp[i]` 表示由 `i` 个连续节点组成的不同 BST 的种数。枚举第 `j` 个节点（`1 <= j <= i`）作为根节点，左边有 `j - 1` 个节点，右边有 `i - j` 个节点，左右组合数为 `dp[j - 1] * dp[i - j]`。
* **完整代码**：
```cpp
class Solution {
public:
    int numTrees(int n) {
        vector<int> dp(n + 1, 0);
        dp[0] = 1; // 空树算 1 种合法结构
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= i; j++) {
                dp[i] += dp[j - 1] * dp[i - j];
            }
        }
        return dp[n];
    }
};
```

### 9. [LeetCode 95] 不同的二叉搜索树 II（构造所有具体树）
* **思路**：和 96 题思想完全一致，只是从“计数”变成“返回所有根节点列表”。当 `start > end` 时，必须在结果集中放入一个 `nullptr`（对应 96 题的 `dp[0] = 1`），这样外层的双层 `for` 循环才能正常笛卡尔积组合出单侧为空的树！
* **完整代码**：
```cpp
class Solution {
public:
    vector<TreeNode*> generateTrees(int n) {
        if (n == 0) return {};
        return build(1, n);
    }
    vector<TreeNode*> build(int start, int end) {
        vector<TreeNode*> res;
        if (start > end) {
            res.push_back(nullptr); // 关键：空子树占一个位置
            return res;
        }
        for (int i = start; i <= end; i++) {
            vector<TreeNode*> lefts = build(start, i - 1);
            vector<TreeNode*> rights = build(i + 1, end);
            for (TreeNode* left : lefts) {
                for (TreeNode* right : rights) {
                    TreeNode* root = new TreeNode(i);
                    root->left = left;
                    root->right = right;
                    res.push_back(root);
                }
            }
        }
        return res;
    }
};
```

---

## 五、 BST 刷题避坑总结
1. **改结构必接返回值**：在 701（插入）和 450（删除）中，递归调用子问题时一定要写 `root->left = func(root->left, ...)`，否则新建或替换的节点无法挂载回原树。
2. **善用“反向中序”**：遇到“累加树”、“第 `k` 大元素”等从大到小处理的问题，把中序遍历的 `left` 和 `right` 互换位置即可。
3. **95 题与 96 题的统一**：`dp[0] = 1` 在 95 题中的具象化体现就是 `if (start > end) return {nullptr};`，漏掉 `nullptr` 会导致一侧子树为空时内层循环直接跳过，丢掉合法答案。