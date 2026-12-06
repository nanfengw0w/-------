# 算法学习笔记：优先队列（堆 / Heap）专题与万能模板

本笔记梳理了 LeetCode 中 7 道经典的优先队列（`priority_queue`）题目，汇总了**通用代码模板**、**核心解题套路**以及**精选完整 AC 代码**。

---

## 一、 四大核心题型与通用代码模板

刷堆的题目，本质上就是识别题目属于以下哪种模型，直接套用对应模板即可。

### 模板 1：静态建堆求 Top K（大顶堆 / 小顶堆）
* **适用场景**：给定一个固定的数组或哈希表统计结果，求前 $K$ 个最大/最小元素。
* **核心模板**：
```cpp
// 1. 区间建堆（O(N) 建堆，默认大顶堆；若求前 K 小则改为 greater<>）
priority_queue<int, vector<int>> pq(nums.begin(), nums.end());

// 2. 弹出前 k-1 个
while (--k > 0 && !pq.empty()) {
    pq.pop();
}
// 此时 pq.top() 即为第 k 大元素
```

### 模板 2：数据流动态第 K 大（定长小顶堆）
* **适用场景**：元素不断动态加入（数据流），随时查询当前第 $K$ 大的元素。
* **核心口诀**：**求第 $K$ 大用小顶堆，求第 $K$ 小用大顶堆**（堆里存的是目前最优秀的 $K$ 个选手，堆顶是这 $K$ 个里的“守门员”）。
* **核心模板**：
```cpp
priority_queue<int, vector<int>, greater<int>> pq; // 维护大小为 k 的小顶堆

void add(int val, int k) {
    if (pq.size() < k) {
        pq.push(val);
    } else if (val > pq.top()) { // 比守门员强，替换掉守门员
        pq.pop();
        pq.push(val);
    }
    // 此时 pq.top() 永远是当前第 k 大
}
```

### 模板 3：动态中位数（对顶堆）
* **适用场景**：数据流动态加入，随时查询中位数或某个动态百分位数。
* **核心模板**：
```cpp
priority_queue<int, vector<int>, less<int>> big;       // 大顶堆：存较小的一半（左半边）
priority_queue<int, vector<int>, greater<int>> small; // 小顶堆：存较大的一半（右半边）

// 约定：big.size() == small.size() 或 big.size() == small.size() + 1
void addNum(int num) {
    if (big.size() == small.size()) {
        small.push(num);
        big.push(small.top());
        small.pop();
    } else {
        big.push(num);
        small.push(big.top());
        big.pop();
    }
}

double findMedian() {
    if (big.size() > small.size()) return big.top();
    return (big.top() + small.top()) / 2.0;
}
```

### 模板 4：多路归并（合并 $M$ 个有序序列）
* **适用场景**：有序矩阵找第 $K$ 小、两个有序数组找前 $K$ 小数对、合并 $K$ 个有序链表、设计推特拉取时间线。
* **核心模板**：
```cpp
struct Node {
    int list_id; // 属于第几路
    int idx;     // 在这一路中的下标
    int val;     // 排序依据的值
};
struct Cmp {
    bool operator()(const Node& a, const Node& b) const {
        return a.val > b.val; // 小顶堆（按 val 升序）
    }
};

// 1. 初始化：把每一路的“第 0 个元素”放入堆中（最多放 min(M, k) 路）
priority_queue<Node, vector<Node>, Cmp> pq;
for (int i = 0; i < min(M, k); i++) {
    if (!lists[i].empty()) {
        pq.push({i, 0, lists[i][0]});
    }
}

// 2. 循环弹出堆顶，并将同一路的下一个元素入堆
while (!pq.empty() && 需要继续取) {
    auto cur = pq.top();
    pq.pop();
    // 记录 cur 的结果...

    int next_idx = cur.idx + 1;
    if (next_idx < lists[cur.list_id].size()) {
        pq.push({cur.list_id, next_idx, lists[cur.list_id][next_idx]});
    }
}
```

---

## 二、 精选题目与完整 AC 代码

下面挑选最具代表性的 5 道经典好题，附上可直接提交的完整代码与关键注释。

### 1. [LeetCode 295] 数据流的中位数（对顶堆经典）
* **题目要点**：动态维护数据流，要求 `addNum` 为 $O(\log N)$，`findMedian` 为 $O(1)$。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
private:
    priority_queue<int, vector<int>, less<int>> big;       // 大顶堆装更小的一半，如 1, 2, 3
    priority_queue<int, vector<int>, greater<int>> small; // 小顶堆装更大的一半，如 4, 5, 6
public:
    MedianFinder() {}
    
    void addNum(int num) {
        if (big.size() == small.size()) {
            // 先去右边过滤一遍，把右边最小的挤到左边
            small.push(num);
            big.push(small.top());
            small.pop();
        } else {
            // 先去左边过滤一遍，把左边最大的挤到右边
            big.push(num);
            small.push(big.top());
            big.pop();
        }
    }
    
    double findMedian() {
        if (big.size() > small.size()) {
            return big.top();
        }
        return (big.top() + small.top()) / 2.0;
    }
};
```

### 2. [LeetCode 703] 数据流中的第 K 大元素（定长小顶堆）
* **题目要点**：构造时可能传入不足 $K$ 个元素，所有入队逻辑统一收口到 `add()` 函数中，代码最简洁。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class KthLargest {
private:
    priority_queue<int, vector<int>, greater<int>> pq; // 小顶堆，维护大小为 k
    int k;
public:
    KthLargest(int k, vector<int>& nums) {
        this->k = k;
        for (int num : nums) {
            add(num);
        }
    }
    
    int add(int val) {
        if (pq.size() < k) {
            pq.push(val);
        } else if (val > pq.top()) {
            pq.pop();
            pq.push(val);
        }
        return pq.top();
    }
};
```

### 3. [LeetCode 373] 查找和最小的 K 对数字（多路归并转化）
* **题目要点**：把 `nums1[i]` 与 `nums2` 组成的数对看成第 `i` 路升序序列，避免把全部 $N_1 \times N_2$ 个数对塞进堆里导致超时/超内存。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct Cmp {
        bool operator()(const vector<int>& a, const vector<int>& b) const {
            return (a[0] + a[1]) > (b[0] + b[1]); // 小顶堆：和小的优先
        }
    };

    vector<vector<int>> kSmallestPairs(vector<int>& nums1, vector<int>& nums2, int k) {
        priority_queue<vector<int>, vector<vector<int>>, Cmp> pq;
        int n1 = nums1.size(), n2 = nums2.size();

        // 每一路的起点入队：{nums1[i], nums2[0], nums2的下标0}
        for (int i = 0; i < min(n1, k); i++) {
            pq.push({nums1[i], nums2[0], 0});
        }

        vector<vector<int>> res;
        while (k > 0 && !pq.empty()) {
            auto cur = pq.top();
            pq.pop();
            res.push_back({cur[0], cur[1]});

            int j = cur[2];
            if (j + 1 < n2) {
                pq.push({cur[0], nums2[j + 1], j + 1});
            }
            k--;
        }
        return res;
    }
};
```

### 4. [LeetCode 378] 有序矩阵中第 K 小的元素（多路归并 + 边界修正）
* **题目要点**：矩阵每行有序，直接视为 $N$ 路归并。**注意循环弹出 $K-1$ 次（`while (--k > 0)`）**，第 $K$ 小的元素恰好留在堆顶。
* **完整代码（已修正循环边界）**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct Node {
        int i;
        int j;
        int val;
    };
    struct Cmp {
        bool operator()(const Node& a, const Node& b) const {
            return a.val > b.val; // 小顶堆
        }
    };

    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n = matrix.size();
        priority_queue<Node, vector<Node>, Cmp> pq;

        // 把前 min(n, k) 行的第 0 列元素放入堆中
        for (int i = 0; i < min(n, k); i++) {
            pq.push({i, 0, matrix[i][0]});
        }

        // 弹出前 k-1 个最小值，第 k 小的就会停留在堆顶
        while (--k > 0) {
            auto cur = pq.top();
            pq.pop();
            int next_j = cur.j + 1;
            if (next_j < n) {
                pq.push({cur.i, next_j, matrix[cur.i][next_j]});
            }
        }
        return pq.top().val;
    }
};
```

### 5. [LeetCode 355] 设计推特（多路归并工程实战）
* **题目要点**：把每个用户的推文列表（按时间倒序）看作一路有序链表，拉取最近 10 条动态就是典型的多路归并。
* **完整代码**：
```cpp
#include <bits/stdc++.h>
using namespace std;

class Twitter {
private:
    struct Tweet {
        int id;
        int time;
    };
    struct Node {
        int uid;  // 用户 id
        int idx;  // 该用户推文列表中的下标
        int id;   // 推文 id
        int time; // 发布时间戳
    };
    struct Cmp {
        bool operator()(const Node& a, const Node& b) const {
            return a.time < b.time; // 大顶堆：时间戳大的（最新的）在堆顶
        }
    };

    int timestamp = 0;
    unordered_map<int, unordered_set<int>> following; // 关注列表
    unordered_map<int, vector<Tweet>> tweets;       // 用户的推文列表

public:
    Twitter() {}
    
    void postTweet(int userId, int tweetId) {
        tweets[userId].push_back({tweetId, timestamp++});
    }
    
    vector<int> getNewsFeed(int userId) {
        priority_queue<Node, vector<Node>, Cmp> pq;

        // 1. 把自己的最新推文入堆
        if (!tweets[userId].empty()) {
            int lastIndex = tweets[userId].size() - 1;
            auto& t = tweets[userId][lastIndex];
            pq.push({userId, lastIndex, t.id, t.time});
        }
        // 2. 把所有关注者的最新推文入堆
        for (int followeeId : following[userId]) {
            if (!tweets[followeeId].empty()) {
                int lastIndex = tweets[followeeId].size() - 1;
                auto& t = tweets[followeeId][lastIndex];
                pq.push({followeeId, lastIndex, t.id, t.time});
            }
        }

        // 3. 多路归并取前 10 条
        vector<int> res;
        while (!pq.empty() && res.size() < 10) {
            auto cur = pq.top();
            pq.pop();
            res.push_back(cur.id);

            int prevIndex = cur.idx - 1;
            if (prevIndex >= 0) {
                auto& t = tweets[cur.uid][prevIndex];
                pq.push({cur.uid, prevIndex, t.id, t.time});
            }
        }
        return res;
    }
    
    void follow(int followerId, int followeeId) {
        if (followeeId == followerId) return; // 不能关注自己
        following[followerId].insert(followeeId);
    }
    
    void unfollow(int followerId, int followeeId) {
        following[followerId].erase(followeeId);
    }
};
```

---

## 三、 高频避坑指南

1. **比较器方向别写反**：`priority_queue` 里的 `Cmp` 返回 `true` 意味着 `a` 的优先级低于 `b`（`a` 会下沉）。记忆口诀：**想让小的浮上来（小顶堆），就写 `return a > b;`**。
2. **`while(k--)` 和 `while(--k)` 的区别**：
   * 如果你要**收集** $K$ 个结果（如 347、373 题），循环里要执行 $K$ 次 `push_back`，用 `while (k-- > 0)`。
   * 如果你要**淘汰**前 $K-1$ 个元素，直接 `return pq.top()`（如 215、378 题），循环里只能 `pop` $K-1$ 次，务必用 `while (--k > 0)`。
3. **结构体初始化**：C++11 及以上支持列表初始化 `pq.push({i, 0, matrix[i][0]})`，非常简洁，无需额外写构造函数。