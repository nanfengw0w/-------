# 算法学习笔记：哈希表全套高频题型与空间优化技巧

本笔记系统梳理了 LeetCode 中 **10 道哈希表与数组技巧经典题**（242、387、49、290、128、138、380、169、645、41），提炼出**五大核心解题模板**，并总结如何将空间复杂度从 $O(N)$ 优化至 $O(1)$（**原地哈希**与**摩尔投票法**）。

---

## 一、 五大核心题型与通用解题模板

### 模板 1：定长数组充当哈希表（字符频次统计）
* **适用场景**：只包含小写字母（26个）或 ASCII 字符（128个）的字符串问题。用 `vector<int> cnt(26, 0)` 替代 `unordered_map`，常数时间更快、内存极小。
* **核心模板**：
```cpp
vector<int> cnt(26, 0);
for (char c : s) cnt[c - 'a']++;
```

### 模板 2：双射映射校验（双哈希表 / Bijection）
* **适用场景**：模式匹配（如 290 单词规律、205 同构字符串），要求建立**一一对应**关系（不能多对一，也不能一对多）。
* **核心模板**：
```cpp
unordered_map<char, string> p2w;
unordered_map<string, char> w2p;
for (int i = 0; i < n; i++) {
    char c = pattern[i];
    string w = words[i];
    if ((p2w.count(c) && p2w[c] != w) || (w2p.count(w) && w2p[w] != c)) {
        return false;
    }
    p2w[c] = w;
    w2p[w] = c;
}
```

### 模板 3：哈希集合找序列起点（O(N) 连续序列）
* **适用场景**：无序数组求最长连续序列，要求 $O(N)$ 时间复杂度（不能排序）。
* **核心技巧**：把所有数丢进 `unordered_set`，**只从“序列的第一个数”（即 `x - 1` 不在集合中的数）开始往后枚举**，保证每个元素最多被访问两次。

### 模板 4：原地哈希（负号标记法，O(1) 空间）
* **适用场景**：长度为 $N$ 的数组，数值范围集中在 $[1, N]$，求缺失的数或重复的数，且要求 **$O(1)$ 额外空间**。
* **核心模板**：利用数组下标 `0 ~ N-1` 映射数字 `1 ~ N`，通过把 `nums[index - 1]` 变成负数来标记 `index` 已经出现过。
```cpp
for (int i = 0; i < n; i++) {
    int index = abs(nums[i]); // 必须取绝对值，因为可能已被前面的元素标为负数
    if (index <= n) {
        nums[index - 1] = -abs(nums[index - 1]); // 强制标负（防止负负得正）
    }
}
```

### 模板 5：摩尔投票法（Boyer-Moore Voting，O(1) 空间）
* **适用场景**：寻找数组中出现次数**严格大于 $\lfloor N/2 \rfloor$** 的绝对众数。
* **核心口诀**：**同归于尽消耗法**——遇到相同阵营票数 `+1`，不同阵营票数 `-1`，票数归零就换下一位候选人，最后留下的必然是绝对众数。

---

## 二、 模块一：基础哈希计数与映射（242、387、49、290）

### 1. [LeetCode 242] 有效的字母异位词
* **思路**：长度不同直接返回 `false`；用长度为 26 的数组，遍历 `s` 时 `+1`，遍历 `t` 时 `-1`，最后检查是否全为 `0`。
* **完整代码**：
```cpp
class Solution {
public:
    bool isAnagram(string s, string t) {
        if (s.size() != t.size()) return false;
        vector<int> arr(26, 0);
        for (int i = 0; i < s.size(); i++) {
            arr[s[i] - 'a']++;
            arr[t[i] - 'a']--;
        }
        for (int count : arr) {
            if (count != 0) return false;
        }
        return true;
    }
};
```

### 2. [LeetCode 387] 字符串中的第一个唯一字符
* **思路**：两次遍历，第一次统计每个字母出现的总次数，第二次按原字符串顺序找到第一个频次为 `1` 的下标。
* **完整代码**：
```cpp
class Solution {
public:
    int firstUniqChar(string s) {
        vector<int> nums(26, 0);
        for (char c : s) nums[c - 'a']++;
        for (int i = 0; i < s.length(); i++) {
            if (nums[s[i] - 'a'] == 1) return i;
        }
        return -1;
    }
};
```

### 3. [LeetCode 49] 字母异位词分组
* **思路**：异位词排序后的字符串完全相同！因此可以将**排序后的字符串作为哈希表的 `key`**，原字符串列表作为 `value` 进行分组。
* **完整代码**：
```cpp
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> keyToArr;
        for (auto& cur : strs) {
            string key = cur;
            sort(key.begin(), key.end());
            keyToArr[key].push_back(cur);
        }
        vector<vector<string>> res;
        for (auto& kv : keyToArr) {
            res.push_back(move(kv.second));
        }
        return res;
    }
};
```

### 4. [LeetCode 290] 单词规律（双射匹配 + 字符串分割）
* **思路**：先按空格切分出 `words` 数组，校验长度是否与 `pattern` 一致，再用**两个哈希表**互相校验双向唯一映射。
* **完整代码**：
```cpp
class Solution {
public:
    bool wordPattern(string pattern, string s) {
        vector<string> words;
        int start = 0;
        while (start < s.size()) {
            int pos = s.find(' ', start);
            if (pos == string::npos) {
                words.push_back(s.substr(start));
                break;
            }
            words.push_back(s.substr(start, pos - start));
            start = pos + 1;
        }
        if (pattern.size() != words.size()) return false;

        unordered_map<char, string> st1; // 字母 -> 单词
        unordered_map<string, char> st2; // 单词 -> 字母
        for (int i = 0; i < pattern.size(); i++) {
            char c = pattern[i];
            string w = words[i];
            if (st1.count(c) && st1[c] != w) return false;
            if (st2.count(w) && st2[w] != c) return false;
            st1[c] = w;
            st2[w] = c;
        }
        return true;
    }
};
```

---

## 三、 模块二：哈希集合与结构设计（128、138、380）

### 5. [LeetCode 128] 最长连续序列
* **思路**：用 `unordered_set` 去重并实现 $O(1)$ 查询。遍历集合，若 `st.count(x - 1)` 存在，说明 `x` 不是连续序列的起点，直接跳过；只有当 `x - 1` 不存在时，才从 `x` 开始不断 `while (st.count(current + 1))` 向右扩展计算长度。
* **完整代码**：
```cpp
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());
        int result = 0;
        for (int x : st) {
            if (st.count(x - 1)) continue; // 不是起点，跳过
            int current = x;
            int len = 1;
            while (st.count(current + 1)) {
                len++;
                current++;
            }
            result = max(result, len);
        }
        return result;
    }
};
```

### 6. [LeetCode 138] 随机链表的复制
* **思路**：由于节点包含随机指针 `random` 可能指向尚未创建的后续节点，采用**两遍遍历 + 节点映射表 `unordered_map<Node*, Node*>`**：第一遍纯创建所有克隆节点，第二遍统一连接 `next` 和 `random` 指针。
* **完整代码**：
```cpp
class Solution {
public:
    Node* copyRandomList(Node* head) {
        unordered_map<Node*, Node*> originToClone; // <原节点, 克隆节点>
        for (Node* p = head; p != nullptr; p = p->next) {
            originToClone[p] = new Node(p->val);
        }
        for (Node* p = head; p != nullptr; p = p->next) {
            if (p->next != nullptr)
                originToClone[p]->next = originToClone[p->next];
            if (p->random != nullptr)
                originToClone[p]->random = originToClone[p->random];
        }
        return originToClone[head];
    }
};
```

### 7. [LeetCode 380] O(1) 时间插入、删除和获取随机元素（⚠️ 含 Bug 修正）
* **思路**：`vector` 支持 $O(1)$ 随机访问和尾部删改，`unordered_map<val, index>` 支持 $O(1)$ 查找元素位置。删除元素时，将 `vector` **最后一个元素覆盖到被删除元素的位置**，更新映射后 `pop_back()`，即可避免数组中间删除导致的 $O(N)$ 搬移。
* **Bug 修正说明**：在 `insert` 时，`temp[val]` 应该记录新插入位置的下标，即 `arr.size()`（在 `push_back` 之前），你原代码写的 `arr.size() - 1` 会导致下标少 1（空数组插入第一个元素时变成了 `-1`）。
* **完整代码（已修正）**：
```cpp
class RandomizedSet {
public:
    unordered_map<int, int> temp; // <数值, 在 arr 中的下标>
    vector<int> arr;              // 存储所有数值

    RandomizedSet() {}
    
    bool insert(int val) {
        if (temp.count(val)) return false;
        temp[val] = arr.size(); // 修正：push_back 前的 size() 正好是新元素的下标
        arr.push_back(val);
        return true;
    }
    
    bool remove(int val) {
        if (!temp.count(val)) return false;
        int index = temp[val]; // 要删除元素的下标
        int last = arr.back(); // 数组末尾元素

        arr[index] = last;     // 用末尾元素覆盖待删位置
        temp[last] = index;    // 更新末尾元素的新下标
        arr.pop_back();
        temp.erase(val);
        return true;
    }
    
    int getRandom() {
        return arr[rand() % arr.size()];
    }
};
```

---

## 四、 模块三：O(1) 空间神技（169、645、41）

### 8. [LeetCode 169] 多数元素（摩尔投票法）
* **思路**：维护候选人 `current` 和净胜票数 `count`。当 `count == 0` 时更换候选人为当前元素；若当前元素等于候选人则 `count++`，否则 `count--`。
* **完整代码**：
```cpp
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int current = 0, count = 0;
        for (int num : nums) {
            if (count == 0) current = num;
            count += (num == current) ? 1 : -1;
        }
        return current;
    }
};
```

### 9. [LeetCode 645] 错误的集合（原地哈希入门）
* **思路**：数组元素本应是 `1 ~ n`，现在有一个重复、一个缺失。遍历数组取 `index = abs(nums[i])`，检查 `nums[index - 1]`：如果已经是负数，说明 `index` 之前出现过（即重复数字）；否则将其乘 `-1` 标记。第二遍遍历找唯一仍为正数的位置 `i`，`i + 1` 即为缺失数字。
* **完整代码**：
```cpp
class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n = nums.size();
        int duplicate = -1, missing = -1;
        for (int i = 0; i < n; i++) {
            int index = abs(nums[i]);
            if (nums[index - 1] < 0)
                duplicate = index;
            else
                nums[index - 1] *= -1;
        }
        for (int i = 0; i < n; i++) {
            if (nums[i] > 0) {
                missing = i + 1;
                break;
            }
        }
        return {duplicate, missing};
    }
};
```

### 10. [LeetCode 41] 缺失的第一个正数（原地哈希进阶 / Hard）
* **思路**：对于长度为 $N$ 的数组，答案一定在 $[1, N+1]$ 之间。
  1. **清洗无效数据**：所有 $\le 0$ 或 $> N$ 的数都不影响答案，统一改写为 `n + 1`。
  2. **原地负号标记**：遍历数组，若 `index = abs(nums[i]) <= n`，则把 `nums[index - 1]` 设为 `-abs(nums[index - 1])`（**注意用 `-abs(...)` 防止重复数字负负得正**）。
  3. **寻找首个正数**：第一个 `nums[i] > 0` 的位置返回 `i + 1`；若全为负数，说明 `1 ~ n` 全齐了，返回 `n + 1`。
* **完整代码**：
```cpp
class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n = nums.size();
        // 1. 把负数、0 和大于 n 的无用数统一清洗为 n + 1
        for (int i = 0; i < n; i++) {
            if (nums[i] <= 0 || nums[i] > n) {
                nums[i] = n + 1;
            }
        }
        // 2. 利用负号原地标记 [1, n] 中出现过的数字
        for (int i = 0; i < n; i++) {
            int index = abs(nums[i]);
            if (index <= n) {
                nums[index - 1] = -abs(nums[index - 1]);
            }
        }
        // 3. 第一个仍为正数的位置，对应的就是缺失的最小正数
        for (int i = 0; i < n; i++) {
            if (nums[i] > 0) return i + 1;
        }
        return n + 1;
    }
};
```

---

## 五、 高频避坑指南

1. **原地哈希必用 `abs()` 和 `-abs()`**：
   * 读取当前值作为下标时必须套 `abs(nums[i])`，因为它可能已经被前面的数字修改成负数了。
   * 标记目标位置时，如果数组中允许重复数字（如第 41 题），不能写 `*=-1`（否则出现偶数次会变回正数），必须写 `= -abs(...)` 强制置负。
2. **380 题删除时的覆盖顺序**：
   * 必须先执行 `arr[index] = last; temp[last] = index;`，再执行 `arr.pop_back(); temp.erase(val);`。如果待删元素恰好就是 `arr` 的最后一个元素，先更新再 `erase(val)` 依然能完美正确处理，无需额外特判！
3. **128 题遍历 `unordered_set` 而非原数组 `nums`**：
   * 如果原数组有大量重复元素（如 `[1, 1, 1, ..., 1]`），遍历 `nums` 会导致重复计算起点；直接遍历去重后的 `st` 可以避免重复无效操作。