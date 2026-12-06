# 算法学习笔记：单调栈全套高频技巧与队列模拟优化

本笔记系统梳理了 LeetCode 中 **5 道单调栈与队列经典代表题**（84、402、853、901、2073），提炼出**单调栈三大核心应用模板**（哨兵边界法、信息压缩法、字符串模拟贪心法）以及**队列模拟的 $O(N)$ 数学公式化技巧**。

---

## 一、 单调栈核心思维与三大通用模板

单调栈的本质是：**在 $O(N)$ 时间内，为每个元素找到其左侧或右侧第一个更大 / 更小的元素**。每个元素最多入栈一次、出栈一次，均摊时间复杂度严格为 $O(N)$。

### 模板 1：单调递增栈 + 两端哨兵（找左右第一个更小元素）

* **适用场景**：柱状图中最大的矩形（84）、接雨水（42）等需要同时确定左右边界的问题。
* **哨兵神技**：在原数组首尾各加一个极小值 `0`，保证**栈永远不会为空**，且**原数组所有元素最终都会被强制弹出结算**，彻底省去循环结束后的残余栈清理代码。
* **核心模板**：

```cpp
int largestRectangle(vector<int>& heights) {
    int n = heights.size();
    vector<int> h(n + 2, 0); // 首尾各加一个高度为 0 的哨兵
    for (int i = 0; i < n; i++) h[i + 1] = heights[i];

    stack<int> st; // 存下标，维持高度单调递增
    int res = 0;
    for (int i = 0; i < n + 2; i++) {
        // 遇到更矮的柱子 h[i]，栈顶柱子的右边界确定为 i
        while (!st.empty() && h[st.top()] > h[i]) {
            int height = h[st.top()];
            st.pop();
            // 弹出后，新的栈顶就是它左侧第一个比它矮的柱子，左边界确定
            int width = i - st.top() - 1;
            res = max(res, height * width);
        }
        st.push(i);
    }
    return res;
}
```

### 模板 2：带状态压缩的单调栈（合并历史信息）

* **适用场景**：股票价格跨度（901）等需要在弹出被淘汰元素时，**继承并累加它们携带的历史信息**的问题。
* **核心模板**：

```cpp
stack<pair<int, int>> st; // <数值, 压缩的跨度/权重>

int next(int val) {
    int span = 1;
    while (!st.empty() && st.top().first <= val) {
        span += st.top().second; // 吸收被淘汰元素的跨度
        st.pop();
    }
    st.push({val, span});
    return span;
}
```

### 模板 3：`string` 直接充当单调栈（字符串字典序贪心）

* **适用场景**：移掉 K 位数字（402）、去除重复字母（316）等需要用栈构建最终字符串的题目。
* **核心优势**：用 `string ans` 代替 `stack<char>`，直接利用 `ans.back()`、`ans.push_back()`、`ans.pop_back()` 操作栈顶，省去最后倒出栈并 `reverse` 的额外步骤。

---

## 二、 经典题目精讲与完整 AC 代码

### 1. [LeetCode 84] 柱状图中最大的矩形（单调栈 + 哨兵巅峰题）

* **题目要点**：给定 $n$ 个非负整数表示柱状图高度，求能勾勒出来的矩形的最大面积。
* **核心思路**：
  * 枚举以每根柱子 `h[mid]` 作为**矩形的高**，向左右扩展直到遇到第一个比它矮的柱子（左边界 `left`、右边界 `right`），此时最大宽度为 `right - left - 1`。
  * 维护一个**严格单调递增栈（存下标）**：当遍历到 `h[i] < h[st.top()]` 时，说明栈顶柱子 `st.top()` 遇到了右侧第一个更矮的柱子 `i`；将其弹出后，**新的栈顶 `st.top()` 恰好就是它左侧第一个更矮的柱子**！
  * **首尾加 `0` 哨兵**：开头加 `0` 保证 `st.pop()` 后栈永不为空（访问 `st.top()` 绝不越界）；结尾加 `0` 保证所有合法柱子最终都会触发 `while` 弹出并结算面积。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        vector<int> h(n + 2, 0);
        for (int i = 0; i < n; i++) {
            h[i + 1] = heights[i]; // 两端各加一个高度为 0 的哨兵
        }
        stack<int> st;
        int res = 0;
        for (int i = 0; i < n + 2; i++) {
            while (!st.empty() && h[st.top()] > h[i]) {
                int height = h[st.top()];
                st.pop();
                int width = i - st.top() - 1;
                res = max(res, height * width);
            }
            st.push(i);
        }
        return res;
    }
};
```

### 2. [LeetCode 402] 移掉 K 位数字（单调递增栈贪心 + `string` 模拟栈）

* **题目要点**：给定数字字符串 `num`，移除 `k` 位数字，使剩下的数字最小（结果不能有前导零）。
* **核心思路**：
  * **贪心策略**：为了让数字尽可能小，高位的数字应该尽可能小。从左到右扫描，只要当前数字 `c` 比栈顶数字小且还有删除名额 `k > 0`，就不断弹出栈顶（保持栈内数字从高位到低位单调不减）。
  * **三个细节边界**：
    1. **前导零顺手过滤**：准备入栈时，若 `ans.empty() && c == '0'`，直接 `continue` 跳过，天生消除前导零。
    2. **名额没用完怎么办**：如果原字符串本身就是单调递增的（如 `"12345"`, `k = 2`），扫描完后 `k` 仍大于 0，直接从末尾弹出剩余的 `k` 个最大数字即可。
    3. **全删光了怎么办**：若最终 `ans.empty()`，返回 `"0"`。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string removeKdigits(string num, int k) {
        string ans; // 直接用 string 模拟单调栈
        for (char c : num) {
            while (!ans.empty() && ans.back() > c && k > 0) {
                ans.pop_back();
                k--;
            }
            if (ans.empty() && c == '0') continue; // 顺手消除前导零
            ans.push_back(c);
        }
        // 若删完后还有剩余名额，从末尾删掉最大的几位
        while (!ans.empty() && k > 0) {
            ans.pop_back();
            k--;
        }
        return ans.empty() ? "0" : ans;
    }
};
```

### 3. [LeetCode 853] 车队（排序 + 单调栈 / 浮点数精度）

* **题目要点**：$n$ 辆车在单车道驶向 `target`，后车不能超车，追上前车后会以慢车速度并排行驶（合并成一个车队）。求最终有多少个车队到达终点。
* **核心思路**：
  * **按起点从近到远降序排序**：离终点越近的车越先决定前方路况，因此将车辆按初始位置 `position` **降序排列**。
  * **计算无阻挡到达时间**：`time = (double)(target - position[i]) / speed[i]`（**必须强转 `(double)` 防止整数除法截断精度**）。
  * **单调栈合并车队**：从最靠近终点的车开始遍历，如果当前车的到达时间 `time <= st.top()`（比前车更早或同时到），说明它一定会在半路追上前车并融入前车队，无需入栈；只有当 `time > st.top()`（追不上前车）时，才会形成一个独立的新车队入栈。最终栈的大小就是车队总数。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<pair<int, double>> cars(n); // <初始位置, 到达终点所需时间>
        for (int i = 0; i < n; i++) {
            cars[i] = {
                position[i],
                (double)(target - position[i]) / speed[i]
            };
        }
        // 按初始位置从大到小排序（离终点最近的排最前面）
        sort(cars.begin(), cars.end(), greater<pair<int, double>>());

        stack<double> st;
        for (int i = 0; i < n; i++) {
            double time = cars[i].second;
            // 追不上前车，自成一个新的车队
            if (st.empty() || time > st.top()) {
                st.push(time);
            }
        }
        return st.size();
    }
};
```

### 4. [LeetCode 901] 股票价格跨度（单调递减栈 + 跨度压缩）

* **题目要点**：在线数据流，每次给出当天股票价格 `price`，返回今天之前（含今天）**连续**小于或等于今天价格的最大天数。
* **核心思路**：
  * 如果把历史每天的价格都存下来往前暴力找，最坏复杂度是 $O(N^2)$。
  * 观察发现：如果今天的价格 `price >= 昨天的价格`，那么昨天以及昨天吞并的所有连续天数，今天全都能一并吞并，且**昨天这个价格以后再也不会成为任何未来日子的阻挡边界了**！
  * 因此在栈中存 `pair<int, int>`（`<价格, 跨度>`），维护一个**严格单调递减栈**。每次弹出 `<= price` 的栈顶时，把它们的跨度累加到今天的 `res` 上再入栈，每个元素最多进出栈一次，均摊时间复杂度 $O(1)$。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class StockSpanner {
private:
    stack<pair<int, int>> st; // <价格, 连续跨度天数>
public:
    StockSpanner() {}
    
    int next(int price) {
        int res = 1;
        while (!st.empty() && st.top().first <= price) {
            res += st.top().second; // 吸收被淘汰价格的历史跨度
            st.pop();
        }
        st.push({price, res});
        return res;
    }
};
```

### 5. [LeetCode 2073] 买票需要的时间（队列模拟转化为 $O(N)$ 数学计算）

* **题目要点**：排队买票，每人每次买 1 张耗时 1 秒，没买完的排到队尾。求第 `k` 个人买完所有 `tickets[k]` 张票需要多少秒。
* **核心思路（直接算每个人对总时间的贡献）**：
  * 无需真的用 `queue` 一步步模拟，直接以第 `k` 个人买完第 `tickets[k]` 张票的瞬间为时间定格点，分两部分计算每个人最多能买几张票：
    1. **排在 `k` 前面以及 `k` 本人（`i <= k`）**：在 `k` 买完最后一张票之前，这些人每轮都会比 `k` 先买到票，最多能买 `min(tickets[k], tickets[i])` 张。
    2. **排在 `k` 后面的人（`i > k`）**：当 `k` 买完第 `tickets[k]` 张票时，游戏立刻结束，排在 `k` 后面的人还没来得及进行最后一轮购买，所以最多只能买 `min(tickets[k] - 1, tickets[i])` 张。
* **完整 AC 代码**：

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int timeRequiredToBuy(vector<int>& tickets, int k) {
        int res = 0;
        for (int i = 0; i < tickets.size(); i++) {
            if (i <= k) {
                res += min(tickets[k], tickets[i]);
            } else {
                res += min(tickets[k] - 1, tickets[i]);
            }
        }
        return res;
    }
};
```

---

## 三、 高频避坑指南

1. **84 题单调栈里存“下标”而不是“高度值”**：因为计算矩形面积需要 `width = right - left - 1`，只有存下标才能算出左右边界的横向距离；高度随时可以通过 `h[st.top()]` 查出来。
2. **853 题整数除法陷阱**：计算时间 `(target - position[i]) / speed[i]` 时，由于分子分母都是 `int`，必须先强转 `(double)` 再做除法，否则 `3 / 2` 会被截断成 `1.0` 导致车队合并判断出错。
3. **402 题删除循环结束后的“残留 `k`”**：千万别忘了第二个 `while (!ans.empty() && k > 0)`，遇到本身就升序的字符串时，全靠这一步从尾部削掉多余的高位大数字。