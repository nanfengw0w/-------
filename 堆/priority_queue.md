# C++ 优先队列（`std::priority_queue`）与自定义比较器笔记

## 一、堆（Heap）基础速览

* **本质**：一棵满足“堆序性”的**完全二叉树**，底层通常直接用一维数组（`std::vector`）按层序存储，无需指针。
* **核心操作复杂度**：
  * 获取堆顶极值 `top()`：$O(1)$
  * 插入元素 `push()` / 弹出堆顶 `pop()`：$O(\log n)$
* **基础定义写法**：
  ```cpp
  #include <queue>
  #include <vector>
  using namespace std;

  // 1. 默认大顶堆（堆顶为最大值）
  priority_queue<int> maxHeap;

  // 2. 小顶堆（堆顶为最小值，三个模板参数缺一不可）
  priority_queue<int, vector<int>, greater<int>> minHeap;
  ```

---

## 二、核心重点：为什么 `priority_queue` 的比较器与 `sort` 相反？

在 `sort` 中，比较器回答的是**“谁排在前面”**；而在 `priority_queue` 中，比较器回答的是**“谁的优先级更低（谁该往下沉）”**。

### 1. 底层规则拆解
`priority_queue` 规定：当 `cmp(a, b)` 返回 `true` 时，代表 **`a` 的优先级低于 `b`**，因此 **`b` 会浮到堆顶（`top()`）**。

* **大顶堆（`less<int>`，即 `a < b`）**：
  当 `a < b` 为 `true` 时，较小的 `a` 优先级更低、往下沉，较大的 `b` 浮到堆顶 $\rightarrow$ **堆顶最大**。
* **小顶堆（`greater<int>`，即 `a > b`）**：
  当 `a > b` 为 `true` 时，较大的 `a` 优先级更低、往下沉，较小的 `b` 浮到堆顶 $\rightarrow$ **堆顶最小**。

### 2. 统一记忆模型（与 `sort` 打通）
可以把底层容器 `vector` 想象成一条**从左到右排列、但只能从最右端（队尾）出队**的通道：
* **`sort` 关注数组最左端（`begin()`）**：使用 `greater<int>` 排序后为 `[10, 8, 5, 2]`，最左边是最大的 `10`。
* **`priority_queue` 把最右端（`back()`）当作堆顶**（因为 `vector` 尾部弹出是 $O(1)$）：同样按 `greater` 排下来，落在最右端出口处的恰好就是最小的 `2`。

### 3. 防错口诀
* **`sort` 里**：想要谁在**前面**，就把谁写在**左边**（如 `return a.val < b.val;` 让小的排前面）。
* **`priority_queue` 里**：想要谁在**堆顶**，就把谁写在**右边**（如 `return a.val > b.val;` 让小的浮向堆顶）。

---

## 三、自定义比较器：推荐 `struct` 仿函数写法

### 1. 为什么推荐 `struct` 而不是 Lambda？
* `sort` 是**函数模板**，调用时直接传入 Lambda 对象，编译器会自动推导其类型。
* `priority_queue` 是**类模板**，声明时尖括号 `<>` 内必须填入明确的**类型名**。Lambda 表达式本质是“有名字的对象、但类型匿名”，强行传入类模板必须写 `decltype(cmp)` 并在构造函数里额外传参 `(cmp)`，写法繁琐且容易漏写。
* 定义 `struct` 并重载 `operator()`（仿函数），可以直接提供一个清晰的类型名，像使用 `greater<int>` 一样直接填入模板参数。

### 2. `struct` 仿函数标准模板
```cpp
// 自定义比较规则：按 pair 的 second 从小到大排列（小顶堆）
struct Cmp {
    bool operator()(const pair<int, int>& a, const pair<int, int>& b) {
        // 口诀：谁在堆顶，谁写右边（a.second > b.second 为 true 时，b 浮向堆顶）
        return a.second > b.second; 
    }
};

// 直接将类型名 Cmp 填入第三个模板参数即可
priority_queue<pair<int, int>, vector<pair<int, int>>, Cmp> pq;
```

