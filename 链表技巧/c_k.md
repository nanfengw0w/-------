# 算法学习笔记：C++ 指针基础与链表高频技巧

本笔记整合了 **C++ 指针底层核心心智模型** 以及 LeetCode 中两道极具代表性的链表操作题：**82. 删除排序链表中的重复元素 II（虚拟头节点技巧）** 与 **25. K 个一组翻转链表（区间翻转 + 递归拼接技巧）**。

---

## 一、 C++ 指针核心操作与成员访问符速查

### 1. 底层心智模型
* **普通对象（如 `int x`、`ListNode node`）**：内存中的**实体盒子**，直接存储具体数据。
* **指针变量（如 `int* a`、`ListNode* cur`）**：记录内存地址的**门牌号纸条**，本身只存地址，不存业务数据。

### 2. 常见指针操作符速查表

| 写法 | 名称 / 动作 | 含义与结果 |
| :--- | :--- | :--- |
| **`a = b;`** | 指针赋值（复制地址） | 让 `a` 和 `b` 指向同一块内存（修改指向） |
| **`*a = *b;`** | 解引用赋值（复制内容） | 不改变指向，把 `b` 指向的值覆盖到 `a` 指向的变量 |
| **`&x`** | 取地址符 | 获取变量 `x` 的内存地址（把实体对象变成指针） |
| **`*a`** | 解引用符（使用时） | 顺着 `a` 的地址找到目标变量本体（把指针还原成对象） |

> **记忆口诀**：声明里的 `*` 是造指针；代码里的 `*` 是找本体；`&` 是问地址；`a = b` 改指向，`*a = *b` 改数值。

### 3. 成员访问符：`.` 与 `->` 的选择

判断用哪一个，**只看符号左边是“实体对象”还是“指针”**：

| 符号左边类型 | 使用符号 | 写法示例 | 底层本质 |
| :--- | :---: | :--- | :--- |
| **实体对象**（`ListNode`） | **`.`**（点） | `dummy.next` | 直接从当前结构体对象中取出成员 `next` |
| **指针**（`ListNode*`） | **`->`**（箭头） | `cur->next` | `(*cur).next` 的简写（先解引用找本体，再用 `.` 访问） |

```cpp
// 栈上创建虚拟头节点（实体对象）的零内存泄漏推荐写法：
ListNode dummy(0, head);   // 实体对象，直接把 next 指向 head
ListNode* cur = &dummy;    // 指针 cur 指向实体 dummy 的地址
return dummy.next;         // 实体对象访问成员用 '.'
```

---

## 二、 链表三大高频代码模板

### 模板 1：虚拟头节点（Dummy Node）防边界特判
* **适用场景**：链表的**头节点本身可能被删除、替换或移动**（如第 82 题头节点可能重复被删、第 203 题移除链表元素、合并链表等）。
* **核心模板**：
```cpp
ListNode dummy(0, head); // 栈上分配，函数结束自动销毁，无需 delete
ListNode* cur = &dummy;
while (cur->next != nullptr) {
    // 站在待删节点的前驱 cur 上进行判断和断链操作
}
return dummy.next;
```

### 模板 2：迭代反转前 $K$ 个节点（三指针穿针引线）
* **适用场景**：反转整条链表，或反转从 `head` 开始的局部 $K$ 个节点。
* **核心模板**：
```cpp
ListNode* reverseK(ListNode* head, int k) {
    ListNode* prev = nullptr;
    ListNode* cur = head;
    while (k-- > 0 && cur != nullptr) {
        ListNode* next = cur->next; // 1. 暂存后继，防止断链丢失
        cur->next = prev;           // 2. 当前节点指针反向
        prev = cur;                 // 3. prev 前进
        cur = next;                 // 4. cur 前进
    }
    return prev; // prev 为翻转后的新头节点，原 head 变成了新尾节点
}
```

---

## 三、 经典链表题目精讲与完整代码

### 1. [LeetCode 82] 删除排序链表中的重复元素 II（虚拟头节点 + 前驱探索）
* **题目要点**：给定已排序链表，删除**所有**存在重复数字的节点，只留下原始链表中没有重复出现的数字（注意：连重复数字本身也要删干净）。
* **解题思路**：
  1. **虚拟头节点**：由于原头节点 `head` 也可能因为重复而被整体删除，创建一个虚拟头节点 `dummy` 接在 `head` 前面，让 `cur` 始终站在**安全确认不重复的最后一个节点**上。
  2. **向前探查两步**：检查 `cur->next` 和 `cur->next->next` 的值是否相等。
     * **若相等**：记录这个重复值 `val`，用内层 `while` 循环不断让 `cur->next = cur->next->next`，把所有等于 `val` 的节点全部跳过（注意：此时 **`cur` 指针本身不能动**，因为跳过这批重复节点后，新的 `cur->next` 可能又是另一组重复数字！）。
     * **若不相等**：说明 `cur->next` 是安全唯一的节点，`cur` 放心地向前走一步 `cur = cur->next`。
* **完整 AC 代码**（已补全 `begin->next = head` 连接）：
```cpp
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        // 创建虚拟头节点，并连接到原链表头部（值 101 避开题目 [-100, 100] 范围）
        ListNode* begin = new ListNode(101, head);
        ListNode* cur = begin;

        while (cur->next != nullptr && cur->next->next != nullptr) {
            int val = cur->next->val;
            if (cur->next->next->val == val) {
                // 发现重复值，循环跳过所有值等于 val 的节点，cur 保持原地不动继续观察
                while (cur->next != nullptr && cur->next->val == val) {
                    cur->next = cur->next->next;
                }
            } else {
                // cur->next 确认安全不重复，游标前进
                cur = cur->next;
            }
        }
        return begin->next;
    }
};
```

### 2. [LeetCode 25] K 个一组翻转链表（局部翻转 + 递归拼接）
* **题目要点**：每 $k$ 个节点一组进行翻转，如果最后剩余节点不足 $k$ 个，则保持原有顺序不翻转。
* **解题思路**：
  1. **探测够不够 $k$ 个**：用指针 `b` 从 `head` 出发向前走 $k$ 步，定位到下一组的起点。如果中途遇到 `nullptr`，说明不足 $k$ 个，直接原样返回 `head`（递归 Base Case）。
  2. **局部翻转当前组**：调用 `reverseK(a, k)` 翻转 `[a, b)` 这 $k$ 个节点，返回新的局部头节点 `newHead`；此时**原来的组头 `a` 恰好变成了翻转后的组尾**。
  3. **递归连接下一组**：递归处理以 `b` 开头的剩余链表 `reverseKGroup(b, k)`，把返回的后续链表头接到当前组尾 `a->next` 上，最终返回 `newHead`。
* **完整 AC 代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode *a = head, *b = head;
        // 1. 向前探路 k 步，不足 k 个直接原样返回
        for (int i = 0; i < k; i++) {
            if (b == nullptr) return head;
            b = b->next;
        }
        // 2. 翻转当前这一组的 k 个节点，newHead 为新头，a 变成新尾
        ListNode* newHead = reverseK(a, k);
        // 3. 把当前组的新尾 a 连接到下一组翻转后的新头上
        a->next = reverseKGroup(b, k);
        return newHead;
    }

    ListNode* reverseK(ListNode* head, int k) {
        ListNode* prev = nullptr;
        ListNode* cur = head;
        while (k-- > 0 && cur != nullptr) {
            ListNode* next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }
        return prev;
    }
};
```

---

## 四、 链表刷题避坑指南

1. **虚拟头节点别忘了连上 `head`**：`new ListNode(101)` 默认 `next` 是 `nullptr`，必须写 `new ListNode(101, head)` 或者手动 `begin->next = head;`。
2. **连续删除时游标 `cur` 不要急着后移**：在 82 题中，删掉一组重复元素后，不能立刻写 `cur = cur->next`，因为接上来的新节点可能紧接着又是一组重复元素（例如 `[1, 1, 2, 2]`），必须留在原地再检查一次。
3. **翻转链表记住“旧头变新尾”**：局部翻转 `[a, b)` 之后，`prev` 是新头，而最初传进去的 `a` 已经自然变成了这一段的尾巴，直接用 `a->next = ...` 往后拼接即可，不需要再遍历找尾巴。