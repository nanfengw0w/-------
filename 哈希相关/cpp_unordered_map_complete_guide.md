# C++ `unordered_map` 完整用法指南

> 面向算法刷题与日常 C++ 使用  
> `unordered_map` 本质上是一个**基于哈希表实现的键值容器**，用于保存 `key -> value` 映射。

---

## 1. 基本概念

`unordered_map` 的特点：

- 保存 `key -> value`
- `key` 唯一
- 元素**无序**
- 查找、插入、删除平均复杂度通常为 `O(1)`
- 最坏情况下可能退化到 `O(n)`
- 底层通常使用哈希表实现

最基本写法：

```cpp
#include <unordered_map>
using namespace std;

unordered_map<int, int> mp;
```

也可以直接：

```cpp
#include <bits/stdc++.h>
using namespace std;
```

---

# 2. 基本声明

模板形式：

```cpp
unordered_map<Key, Value> mp;
```

例如：

```cpp
unordered_map<int, int> mp1;
unordered_map<string, int> mp2;
unordered_map<int, string> mp3;
unordered_map<char, int> mp4;
```

含义：

```cpp
unordered_map<string, int> age;
```

表示：

```text
string -> int
```

例如：

```cpp
age["Alice"] = 20;
age["Bob"] = 21;
```

---

# 3. 初始化

## 3.1 空哈希表

```cpp
unordered_map<int, int> mp;
```

## 3.2 初始化列表

```cpp
unordered_map<string, int> mp = {
    {"Alice", 20},
    {"Bob", 21},
    {"Tom", 18}
};
```

也可以：

```cpp
unordered_map<int, string> mp{
    {1, "one"},
    {2, "two"},
    {3, "three"}
};
```

---

# 4. 插入元素

---

## 4.1 使用 `[]`

最常用：

```cpp
unordered_map<int, int> mp;

mp[1] = 100;
mp[2] = 200;
```

相当于：

```text
1 -> 100
2 -> 200
```

如果 key 已存在：

```cpp
mp[1] = 999;
```

会直接修改 value。

---

## 4.2 使用 `insert`

```cpp
mp.insert({1, 100});
```

或者：

```cpp
mp.insert(make_pair(2, 200));
```

注意：

```cpp
mp.insert({1, 999});
```

如果 `1` 已经存在，默认**不会覆盖原来的 value**。

---

## 4.3 使用 `emplace`

```cpp
mp.emplace(1, 100);
mp.emplace(2, 200);
```

通常可以避免额外对象构造。

算法题里一般直接：

```cpp
mp[key] = value;
```

就足够了。

---

# 5. 修改元素

使用 `[]`：

```cpp
unordered_map<string, int> mp;

mp["apple"] = 10;
mp["apple"] = 20;
```

最终：

```text
apple -> 20
```

---

# 6. 查询元素

## 6.1 使用 `find`

推荐。

```cpp
auto it = mp.find(key);

if (it != mp.end()) {
    // 找到了
}
```

例如：

```cpp
unordered_map<int, int> mp;

mp[10] = 100;

if (mp.find(10) != mp.end()) {
    cout << "找到";
}
```

---

## 6.2 获取 value

`find` 返回的是迭代器：

```cpp
auto it = mp.find(10);

if (it != mp.end()) {
    cout << it->first;
    cout << it->second;
}
```

其中：

```cpp
it->first
```

是 key。

```cpp
it->second
```

是 value。

---

# 7. `count`

可以判断某个 key 是否存在：

```cpp
if (mp.count(key)) {
    cout << "存在";
}
```

对于 `unordered_map`：

```cpp
mp.count(key)
```

只可能返回：

```text
0
1
```

因为 key 不允许重复。

例如：

```cpp
unordered_map<int, int> mp;

mp[5] = 100;

cout << mp.count(5); // 1
cout << mp.count(6); // 0
```

算法题中经常写：

```cpp
if (mp.count(need)) {
    ...
}
```

比：

```cpp
if (mp.find(need) != mp.end()) {
    ...
}
```

更短。

---

# 8. `contains`（C++20）

C++20 开始可以：

```cpp
if (mp.contains(key)) {
    ...
}
```

例如：

```cpp
unordered_map<int, int> mp;

mp[1] = 10;

if (mp.contains(1)) {
    cout << "存在";
}
```

非常直观。

但如果题目平台使用较老的 C++ 标准，就继续用：

```cpp
find
```

或：

```cpp
count
```

---

# 9. `operator[]` 的重要陷阱

这是 `unordered_map` 最重要的知识点之一。

假设：

```cpp
unordered_map<int, int> mp;
```

执行：

```cpp
cout << mp[100];
```

即使 `100` 不存在，程序也会：

1. 创建 key `100`
2. value 使用默认值
3. `int` 默认值为 `0`

最终：

```text
100 -> 0
```

所以：

```cpp
mp[key]
```

不仅仅是“查询”，它可能会**插入元素**。

---

## 错误示例

如果只是判断存在：

```cpp
if (mp[key]) {
    ...
}
```

这可能偷偷向哈希表中插入新元素。

推荐：

```cpp
if (mp.find(key) != mp.end()) {
    ...
}
```

或者：

```cpp
if (mp.count(key)) {
    ...
}
```

---

# 10. `at`

可以读取已经存在的 key：

```cpp
cout << mp.at(10);
```

区别：

### `[]`

```cpp
mp[10]
```

如果不存在，会自动创建。

### `at`

```cpp
mp.at(10)
```

如果不存在，会抛出：

```text
std::out_of_range
```

所以：

```cpp
unordered_map<int, int> mp;

mp[1] = 100;

cout << mp.at(1);
```

正常。

但：

```cpp
cout << mp.at(999);
```

会报异常。

---

# 11. 遍历 `unordered_map`

---

## 11.1 范围 for

```cpp
for (auto& p : mp) {
    cout << p.first << " " << p.second << endl;
}
```

---

## 11.2 结构化绑定

C++17：

```cpp
for (auto& [key, value] : mp) {
    cout << key << " " << value << endl;
}
```

更推荐这种写法。

---

## 11.3 注意遍历顺序

例如：

```cpp
unordered_map<int, int> mp;

mp[1] = 10;
mp[2] = 20;
mp[3] = 30;
```

遍历结果不保证：

```text
1
2
3
```

可能是：

```text
3
1
2
```

因为：

```cpp
unordered_map
```

本身没有顺序保证。

如果需要排序，请使用：

```cpp
map
```

---

# 12. 删除元素

## 12.1 按 key 删除

```cpp
mp.erase(key);
```

例如：

```cpp
mp.erase(10);
```

---

## 12.2 按迭代器删除

```cpp
auto it = mp.find(10);

if (it != mp.end()) {
    mp.erase(it);
}
```

---

# 13. 清空

```cpp
mp.clear();
```

清空全部元素。

---

# 14. 获取元素数量

```cpp
mp.size();
```

例如：

```cpp
cout << mp.size();
```

---

# 15. 判断是否为空

```cpp
if (mp.empty()) {
    cout << "空";
}
```

---

# 16. 常用操作总结

| 操作 | 写法 |
|---|---|
| 声明 | `unordered_map<int,int> mp;` |
| 插入/修改 | `mp[key] = value;` |
| 查询 | `mp.find(key)` |
| 判断存在 | `mp.find(key) != mp.end()` |
| 简单判断存在 | `mp.count(key)` |
| C++20 判断存在 | `mp.contains(key)` |
| 删除 | `mp.erase(key)` |
| 获取数量 | `mp.size()` |
| 判断为空 | `mp.empty()` |
| 清空 | `mp.clear()` |
| 遍历 | `for(auto &[k,v] : mp)` |

---

# 17. 时间复杂度

平均情况下：

| 操作 | 平均复杂度 |
|---|---:|
| 查找 | `O(1)` |
| 插入 | `O(1)` |
| 删除 | `O(1)` |
| 遍历全部元素 | `O(n)` |

最坏情况下：

```text
O(n)
```

因为大量 key 可能发生哈希冲突。

---

# 18. `unordered_map` 的底层结构

可以简单理解成：

```text
key
 ↓
hash(key)
 ↓
桶编号
 ↓
bucket
 ↓
找到 value
```

例如：

```cpp
unordered_map<int, string> mp;
```

存入：

```cpp
mp[15] = "hello";
```

假设：

```text
hash(15) % bucket_count = 5
```

那么：

```text
bucket[5]
    ↓
{15, "hello"}
```

查询：

```cpp
mp.find(15)
```

时，再计算：

```text
hash(15)
```

快速找到对应桶。

---

# 19. 哈希冲突

不同的 key 有可能得到相同的位置：

```text
15 % 10 = 5
25 % 10 = 5
35 % 10 = 5
```

这叫：

```text
hash collision
```

哈希冲突。

实现通常会通过桶结构等方式解决。

如果冲突特别严重：

```text
O(1)
```

可能退化成：

```text
O(n)
```

---

# 20. `bucket_count`

获取桶数量：

```cpp
cout << mp.bucket_count();
```

---

# 21. `bucket`

查看某个 key 位于哪个 bucket：

```cpp
cout << mp.bucket(key);
```

---

# 22. `load_factor`

负载因子：

```text
元素数量 / bucket 数量
```

C++：

```cpp
cout << mp.load_factor();
```

例如：

```text
元素 = 10
bucket = 20

load_factor = 0.5
```

---

# 23. `max_load_factor`

查看最大负载因子：

```cpp
cout << mp.max_load_factor();
```

也可以设置：

```cpp
mp.max_load_factor(0.7);
```

负载因子过高时，会增加哈希冲突概率。

---

# 24. `rehash`

手动调整 bucket 数量：

```cpp
mp.rehash(1000);
```

---

# 25. `reserve`

如果提前知道大概会插入多少元素，可以：

```cpp
mp.reserve(100000);
```

这样可以减少扩容和 rehash 次数。

算法题数据量较大时比较有用。

例如：

```cpp
unordered_map<int, int> mp;
mp.reserve(nums.size());
```

---

# 26. `reserve` 和 `rehash` 的区别

可以简单理解：

### reserve

告诉容器：

```text
我准备存大约多少个元素
```

例如：

```cpp
mp.reserve(100000);
```

### rehash

告诉容器：

```text
至少准备多少个 bucket
```

例如：

```cpp
mp.rehash(100000);
```

通常业务代码和算法题优先：

```cpp
reserve
```

---

# 27. Two Sum 示例详解

你的代码：

```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,int> valToIndex;

        for(int i = 0; i < nums.size(); i++) {
            int need = target - nums[i];

            if(valToIndex.find(need) != valToIndex.end()) {
                return {valToIndex[need], i};
            }

            valToIndex[nums[i]] = i;
        }

        return {};
    }
};
```

---

## 核心思想

假设：

```cpp
nums = {2, 7, 11, 15}
target = 9
```

首先：

```cpp
i = 0
nums[i] = 2
```

需要：

```cpp
need = 9 - 2 = 7
```

当前哈希表为空：

```text
{}
```

找不到 7。

所以：

```cpp
valToIndex[2] = 0;
```

哈希表变成：

```text
2 -> 0
```

继续：

```cpp
i = 1
nums[i] = 7
```

需要：

```cpp
need = 9 - 7 = 2
```

检查：

```cpp
valToIndex.find(2)
```

发现：

```text
2 -> 0
```

存在。

因此返回：

```cpp
{0, 1}
```

---

# 28. 为什么先查询，再插入？

你的代码：

```cpp
if(valToIndex.find(need) != valToIndex.end()) {
    return {valToIndex[need], i};
}

valToIndex[nums[i]] = i;
```

顺序非常重要。

例如：

```cpp
nums = {3, 3}
target = 6
```

第一次：

```text
nums[0] = 3
need = 3
```

此时哈希表为空，找不到。

然后：

```text
3 -> 0
```

第二次：

```text
nums[1] = 3
need = 3
```

这时找到：

```text
3 -> 0
```

于是：

```cpp
return {0, 1};
```

正确。

---

# 29. Two Sum 更简洁写法

使用 `count`：

```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> mp;

        for (int i = 0; i < nums.size(); i++) {
            int need = target - nums[i];

            if (mp.count(need)) {
                return {mp[need], i};
            }

            mp[nums[i]] = i;
        }

        return {};
    }
};
```

---

# 30. 使用迭代器避免二次查找

你的代码：

```cpp
if(valToIndex.find(need) != valToIndex.end()) {
    return {valToIndex[need], i};
}
```

实际上查找了两次：

第一次：

```cpp
find(need)
```

第二次：

```cpp
valToIndex[need]
```

可以优化为：

```cpp
auto it = valToIndex.find(need);

if (it != valToIndex.end()) {
    return {it->second, i};
}
```

完整版本：

```cpp
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> valToIndex;

        for (int i = 0; i < nums.size(); i++) {
            int need = target - nums[i];

            auto it = valToIndex.find(need);

            if (it != valToIndex.end()) {
                return {it->second, i};
            }

            valToIndex[nums[i]] = i;
        }

        return {};
    }
};
```

这是比较推荐的写法。

---

# 31. 典型用法：统计出现次数

```cpp
vector<int> nums = {1, 2, 2, 3, 3, 3};

unordered_map<int, int> cnt;

for (int x : nums) {
    cnt[x]++;
}
```

最终：

```text
1 -> 1
2 -> 2
3 -> 3
```

这里：

```cpp
cnt[x]++;
```

非常常用。

原因是：

如果 `x` 不存在：

```cpp
cnt[x]
```

会自动创建：

```text
x -> 0
```

然后：

```cpp
++
```

变成：

```text
x -> 1
```

---

# 32. 典型用法：判断元素是否出现过

```cpp
unordered_map<int, bool> seen;

for (int x : nums) {
    if (seen[x]) {
        cout << "重复";
    }

    seen[x] = true;
}
```

不过如果只需要判断存在性，更推荐：

```cpp
unordered_set<int>
```

---

# 33. 典型用法：记录下标

```cpp
unordered_map<int, int> index;

for (int i = 0; i < nums.size(); i++) {
    index[nums[i]] = i;
}
```

Two Sum 就属于这种模式。

---

# 34. 典型用法：字符串计数

```cpp
vector<string> words = {
    "apple",
    "banana",
    "apple"
};

unordered_map<string, int> cnt;

for (auto& word : words) {
    cnt[word]++;
}
```

结果：

```text
apple -> 2
banana -> 1
```

---

# 35. 典型用法：字符计数

算法题非常常见：

```cpp
string s = "abacaba";

unordered_map<char, int> cnt;

for (char c : s) {
    cnt[c]++;
}
```

---

# 36. 典型用法：分组

例如：

```cpp
unordered_map<int, vector<int>> groups;
```

可以写：

```cpp
groups[1].push_back(10);
groups[1].push_back(20);
groups[2].push_back(30);
```

得到：

```text
1 -> [10, 20]
2 -> [30]
```

---

# 37. value 可以是任何常见类型

```cpp
unordered_map<int, vector<int>> mp;
unordered_map<string, vector<string>> mp2;
unordered_map<int, pair<int,int>> mp3;
unordered_map<string, bool> mp4;
```

例如：

```cpp
unordered_map<string, vector<int>> grades;

grades["Tom"].push_back(90);
grades["Tom"].push_back(85);
```

---

# 38. key 有什么要求？

key 必须能够：

1. 判断是否相等
2. 计算 hash

常见类型已经支持：

```cpp
int
long long
char
string
pointer
```

例如：

```cpp
unordered_map<int, int>
unordered_map<long long, int>
unordered_map<string, int>
unordered_map<char, int>
```

---

# 39. 为什么 `pair<int,int>` 不能直接当 key？

下面写法在很多 C++ 环境中不能直接使用：

```cpp
unordered_map<pair<int,int>, int> mp;
```

原因是：

标准库并不一定为：

```cpp
pair<int,int>
```

提供默认 `std::hash`。

因此需要自定义哈希函数。

---

# 40. 自定义 hash

例如：

```cpp
struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        return hash<int>()(p.first) ^ (hash<int>()(p.second) << 1);
    }
};
```

使用：

```cpp
unordered_map<pair<int,int>, int, PairHash> mp;
```

完整：

```cpp
#include <bits/stdc++.h>
using namespace std;

struct PairHash {
    size_t operator()(const pair<int, int>& p) const {
        return hash<int>()(p.first)
             ^ (hash<int>()(p.second) << 1);
    }
};

int main() {
    unordered_map<pair<int,int>, int, PairHash> mp;

    mp[{1, 2}] = 100;
    mp[{3, 4}] = 200;

    cout << mp[{1, 2}];
}
```

---

# 41. 自定义结构体作为 key

例如：

```cpp
struct Point {
    int x;
    int y;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};
```

然后定义 hash：

```cpp
struct PointHash {
    size_t operator()(const Point& p) const {
        return hash<int>()(p.x)
             ^ (hash<int>()(p.y) << 1);
    }
};
```

使用：

```cpp
unordered_map<Point, int, PointHash> mp;
```

---

# 42. `unordered_map` 和 `map`

| 特性 | `unordered_map` | `map` |
|---|---|---|
| 底层 | 哈希表 | 红黑树 |
| 顺序 | 无序 | key 自动排序 |
| 查找 | 平均 `O(1)` | `O(log n)` |
| 插入 | 平均 `O(1)` | `O(log n)` |
| 删除 | 平均 `O(1)` | `O(log n)` |
| 最坏查找 | `O(n)` | `O(log n)` |
| lower_bound | 不支持 | 支持 |

如果只是：

```text
查找
计数
记录下标
判断存在
```

通常优先：

```cpp
unordered_map
```

如果需要：

```text
排序
前驱
后继
lower_bound
upper_bound
```

使用：

```cpp
map
```

---

# 43. `unordered_map` 和 `unordered_set`

### unordered_map

保存：

```text
key -> value
```

例如：

```cpp
unordered_map<int, int> mp;
```

### unordered_set

只保存：

```text
key
```

例如：

```cpp
unordered_set<int> st;
```

如果只是判断：

```text
某个数字出现过没有
```

通常用：

```cpp
unordered_set
```

更合适。

---

# 44. 迭代器失效

这是进阶但很重要。

如果 `unordered_map` 在插入过程中发生：

```text
rehash
```

原有迭代器可能失效。

例如：

```cpp
auto it = mp.find(1);

mp[100000] = 1;
```

如果后面的插入触发 rehash：

```cpp
it
```

可能不能继续安全使用。

算法题里通常影响不大，但工程代码需要注意。

---

# 45. 不要依赖元素顺序

错误思路：

```cpp
unordered_map<int, int> mp;

for (auto& [k, v] : mp) {
    // 假设 k 从小到大
}
```

这是不保证的。

如果需要：

```text
key 从小到大
```

请使用：

```cpp
map<int, int>
```

---

# 46. 常见坑：使用 `[]` 判断是否存在

不推荐：

```cpp
if (mp[key]) {
    ...
}
```

原因：

如果 key 不存在，会创建：

```text
key -> 默认值
```

正确：

```cpp
if (mp.find(key) != mp.end()) {
    ...
}
```

或者：

```cpp
if (mp.count(key)) {
    ...
}
```

---

# 47. 常见坑：value 为 0 时判断错误

例如：

```cpp
mp[5] = 0;
```

然后：

```cpp
if (mp[5]) {
    ...
}
```

条件为 false。

但：

```text
key = 5
```

其实存在。

因此：

```cpp
if (mp.count(5))
```

才是在判断 key 是否存在。

---

# 48. 常见坑：遍历过程中直接 erase

例如：

```cpp
for (auto it = mp.begin(); it != mp.end(); ++it) {
    if (it->second == 0) {
        mp.erase(it);
    }
}
```

这样容易导致迭代器失效。

推荐：

```cpp
for (auto it = mp.begin(); it != mp.end(); ) {
    if (it->second == 0) {
        it = mp.erase(it);
    } else {
        ++it;
    }
}
```

---

# 49. 常见坑：大量数据时反复 rehash

如果已经知道可能有：

```text
1000000
```

个元素：

```cpp
unordered_map<int, int> mp;
mp.reserve(1000000);
```

可以减少多次扩容。

---

# 50. 高频算法模板

## 模板 1：计数

```cpp
unordered_map<int, int> cnt;

for (int x : nums) {
    cnt[x]++;
}
```

---

## 模板 2：判断是否存在

```cpp
if (mp.find(x) != mp.end()) {
    ...
}
```

或：

```cpp
if (mp.count(x)) {
    ...
}
```

---

## 模板 3：记录位置

```cpp
unordered_map<int, int> pos;

for (int i = 0; i < nums.size(); i++) {
    pos[nums[i]] = i;
}
```

---

## 模板 4：Two Sum

```cpp
unordered_map<int, int> mp;

for (int i = 0; i < nums.size(); i++) {
    int need = target - nums[i];

    auto it = mp.find(need);

    if (it != mp.end()) {
        return {it->second, i};
    }

    mp[nums[i]] = i;
}
```

---

## 模板 5：统计字符串

```cpp
unordered_map<string, int> cnt;

for (const string& s : words) {
    cnt[s]++;
}
```

---

## 模板 6：分组

```cpp
unordered_map<int, vector<int>> groups;

for (int x : nums) {
    groups[x % 10].push_back(x);
}
```

---

# 51. 最常用的 8 个知识点

刷算法题时，优先记住：

```cpp
unordered_map<int, int> mp;
```

### 1. 插入

```cpp
mp[key] = value;
```

### 2. 计数

```cpp
mp[key]++;
```

### 3. 查找

```cpp
mp.find(key)
```

### 4. 判断存在

```cpp
mp.find(key) != mp.end()
```

### 5. 简写判断

```cpp
mp.count(key)
```

### 6. 读取

```cpp
mp[key]
```

### 7. 删除

```cpp
mp.erase(key);
```

### 8. 遍历

```cpp
for (auto& [key, value] : mp) {
    ...
}
```

掌握这些，已经足够覆盖绝大多数算法题中的 `unordered_map` 用法。

---

# 52. 一句话记忆

```text
unordered_map<Key, Value>
```

就是：

```text
通过 Key 快速找到 Value
```

典型用途：

```text
元素 -> 出现次数
元素 -> 下标
名字 -> 信息
字符 -> 频率
状态 -> 结果
```

刷题时看到：

```text
“快速查询某个值是否出现过”
“统计频率”
“记录某个值之前的位置”
“建立值到信息的映射”
```

第一反应通常就可以考虑：

```cpp
unordered_map
```
