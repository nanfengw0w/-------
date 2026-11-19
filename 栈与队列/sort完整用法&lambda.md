# C++ `std::sort` 预设比较器与 Lambda 表达式笔记

## 一、`std::sort` 预设比较器（全自动挡）

### 1. 预设函数 `greater`：从大到小（降序）

* **语法结构拆解**：`greater<你要排的元素类型>()`
  * `greater<...>` 是模板类，尖括号里填容器里存的是什么类型。
  * 最后的 `()` 是固定写法，用来实例化一个临时的比较器对象。

```cpp
// 1. 整数降序
vector<int> nums = {5, 2, 9, 1};
sort(nums.begin(), nums.end(), greater<int>());
// 结果：{9, 5, 2, 1}

// 2. 字符串按字典序降序
vector<string> words = {"apple", "banana", "pear"};
sort(words.begin(), words.end(), greater<string>());
// 结果：{"pear", "banana", "apple"}

// 3. pair 降序
vector<pair<int, double>> cars;
sort(cars.begin(), cars.end(), greater<pair<int, double>>());
// 结果：先按 first 从大到小；first 相同再按 second 从大到小
```

### 2. 预设函数 `less`：显式指定从小到大（升序）

`less<元素类型>()` 的规则和**不写第三个参数**完全一模一样。平时在 `sort` 里很少单独写它（因为省事直接不写），它存在的意义主要是为了和 `greater` 形成对称，或者在 `priority_queue`（优先队列）等其他容器里需要显式占位时使用。

```cpp
vector<int> nums = {5, 2, 9, 1};

// 下面这两行代码效果 100% 相同：
sort(nums.begin(), nums.end());
sort(nums.begin(), nums.end(), less<int>());
```

### 3. 偷懒技巧：自动推导元素类型（C++14 及以上）

尖括号内可以留空，让编译器自动推导容器里的元素类型：

```cpp
vector<int> a = {1, 3, 2};
sort(a.begin(), a.end(), greater<>()); // 自动推导为 greater<int>()

vector<pair<int, double>> cars;
sort(cars.begin(), cars.end(), greater<>()); // 自动推导为 greater<pair<int, double>>()
```

## 二、Lambda 表达式（匿名函数）

### 1. 什么是 Lambda 表达式？

Lambda 表达式（也叫**匿名函数**），说白了就是“没有名字、随用随写、用完即扔”的迷你函数。

#### 基本语法结构

```cpp
[捕获列表](参数列表) {
    函数体;
}
```

* **`[]` 捕获列表（最重要、最特殊的标志）**：用来告诉编译器“这个匿名函数能不能使用外面定义的局部变量？”
  * `[]`（空）：不捕获任何外部变量（只用自己括号里的参数，就像 `sort` 里的写法）。
  * `[=]`：按值捕获外面所有的局部变量（只读拷贝，里面改了不影响外面）。
  * `[&]`：按引用捕获外面所有的局部变量（可读可改，直接操作外面的变量，刷题最常用）。
  * `[x, &y]`：指定 `x` 按值拷贝，`y` 按引用传递。
* **`()` 参数列表**：和普通函数的参数一模一样，比如 `(int a, int b)`。如果没有参数，括号甚至可以省略。
* **`{}` 函数体**：写具体逻辑和 `return` 语句。编译器会自动根据你的 `return` 语句推断返回值类型，不需要手动写 `bool` 或 `int`。

### 2. 传统写法 vs Lambda 写法

#### 传统写法

```cpp
// 还得专门想个名字叫 cmp，写在外面割裂了代码逻辑
bool cmp(int a, int b) {
    return abs(a) < abs(b);
}

int main() {
    vector<int> nums = {-4, 2, -1, 3};
    sort(nums.begin(), nums.end(), cmp); // 把函数名传进去
}
```

#### Lambda 写法

```cpp
int main() {
    vector<int> nums = {-4, 2, -1, 3};
    // 省去函数名，直接把规则写在第三个参数的位置
    sort(nums.begin(), nums.end(), [](int a, int b) {
        return abs(a) < abs(b);
    });
}
```

> **核心理解方式**：
> 把 `(int a, int b)` 想象成排队时的前后两个人：`a` 在前面（左边），`b` 在后面（右边）。
> `return` 后面的条件，就是“允许 `a` 排在 `b` 前面的条件”（返回 `true` 就让 `a` 站前面，返回 `false` 就把它们调换位置）。

## 三、刷题高频自定义排序情景

### 情景 1：基础升降序（一维数组）

**需求**：给你一个整数数组 `nums = {3, 1, 4, 2}`，要求从大到小排序。

```cpp
// 规则：谁大，谁排前面 (a > b)
sort(nums.begin(), nums.end(), [](int a, int b) {
    return a > b; 
});
// 结果：{4, 3, 2, 1}
```

### 情景 2：区间问题（二维数组 / `pair` 按特定字段排）

**需求**：LeetCode 合并区间 / 射气球问题。每个元素是 `[起点, 终点]`，要求按终点从小到大排序。

```cpp
vector<vector<int>> intervals = {{1, 5}, {2, 3}, {4, 6}};

// 规则：比较两个区间 a 和 b 的终点（下标 1）
sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
    return a[1] < b[1]; 
});
// 结果：{{2, 3}, {1, 5}, {4, 6}}
```

### 情景 3：多关键字排序（成绩单排名）

**需求**：有一批学生 `{姓名, 分数, 年龄}`，要求按分数从高到低排；如果分数相同，按年龄从小到大排。

```cpp
struct Student {
    string name;
    int score;
    int age;
};

vector<Student> stu = {{"Alice", 90, 20}, {"Bob", 95, 19}, {"Cindy", 90, 18}};

sort(stu.begin(), stu.end(), [](const Student& a, const Student& b) {
    // 1. 第一关键字：分数不同时，分数高的在前
    if (a.score != b.score) {
        return a.score > b.score;
    }
    // 2. 第二关键字：分数相同时，年龄小的在前
    return a.age < b.age;
});
// 结果：Bob(95, 19) -> Cindy(90, 18) -> Alice(90, 20)
```

### 情景 4：特殊拼接规则（LeetCode 179. 最大数）

**需求**：给你一组非负整数字符串 `{"3", "30", "34"}`，重新排列它们的顺序使之组成一个最大的整数。
*(注：直接比字典序 `"30" > "3"` 是错的，因为 `"330"` 比 `"303"` 大。)*

```cpp
vector<string> strs = {"3", "30", "34"};

// 规则：如果 a 拼在 b 前面 (a + b) 比 b 拼在 a 前面 (b + a) 更大，则 a 排前面
sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
    return a + b > b + a;
});
// 结果：{"34", "3", "30"} -> 拼出 "34330"
```

## 四、避坑铁律：为什么比较器不能带 `=`（必须严格小于/大于）？

在自定义比较器时，C++ 要求满足**严格弱序（Strict Weak Ordering）**，其中最关键的一条死规矩是：**当两个元素相等时，必须返回 `false`**（即只能写 `<` 或 `>`，绝对不能写 `<=` 或 `>=`）。

### 1. 逻辑上会陷入死锁矛盾
比较器 `cmp(a, b)` 的含义是：**“`a` 必须严格排在 `b` 的前面”**。
假设有两个相等的元素 $A = 5$ 和 $B = 5$，如果写了 `return a <= b;`：
* 系统问：$A$ 必须排在 $B$ 前面吗？回答：`true`（$5 \le 5$）。
* 系统再问：$B$ 必须排在 $A$ 前面吗？依然回答：`true`（$5 \le 5$）。

这就产生了“$A$ 必须在 $B$ 前面，同时 $B$ 又必须在 $A$ 前面”的逻辑悖论。

### 2. 底层指针越界导致程序崩溃（Runtime Error）
`std::sort` 底层在执行快速排序分区（Partition）时，为了追求性能，**移动指针时不检查数组边界**。它的内部循环逻辑大致如下：

```cpp
// 底层源码简化示意：只要当前元素“应该排在 pivot 前面”，指针 i 就一直往右走
while (cmp(*i, pivot)) {
    ++i;
}
```

* **正确写法（`<` 或 `>`）**：由于数组里包含基准值 `pivot` 自己，当指针 `i` 走到 `pivot` 的位置时，`cmp(pivot, pivot)` 返回 **`false`**，循环**必然会停下来**，绝不会越界。
* **错误写法（`<=` 或 `>=`）**：如果数组里全是相等的元素（如 `{5, 5, 5, 5}`），`cmp(5, 5)` 永远返回 **`true`**，指针 `i` 走到数组末尾也不会停下，直接冲出数组边界访问非法内存，触发 **段错误（Segmentation Fault / Runtime Error）**。

> **总结口诀**：自定义比较器的最后一行 `return`，永远只用 `<` 或 `>`，绝不带 `=`。