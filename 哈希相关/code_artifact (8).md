# 算法学习笔记：哈希表全套高频题型与空间优化技巧（C++）

本笔记系统梳理了 LeetCode 中 **13 道哈希表与数组技巧经典题**（242、387、49、290、2301、128、138、380、560、3、169、645、41），提炼出**七大核心解题模板**，并总结如何将空间复杂度从 $O(N)$ 优化至 $O(1)$（**原地哈希**与**摩尔投票法**）。

---

## 一、 七大核心题型与通用解题模板

### 模板 1：定长数组充当哈希表（字符频次与 ASCII 映射）
* **适用场景**：只包含小写字母（26 个）或 ASCII 字符（128 个）的字符串问题。用 `vector<int> cnt(26, 0)` 或 `bool ok[128][128]` 替代 `unordered_map`，常数时间极快、无哈希冲突开销。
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

### 模板 4：前缀和 + 哈希表（子数组目标和计数）
* **适用场景**：数组中存在**负数或 0**（导致滑动窗口单调性失效），求连续子数组之和等于 `k` 的个数。
* **核心公式**：子数组 `[j..i-1]` 的和为 `preSum[i] - preSum[j] == k` $\iff$ 统计之前有多少个前缀和等于 `preSum[i] - k`。**注意必须初始化 `count[0] = 1`**（表示空前缀，兼容从下标 `0` 开始的子数组）。
```cpp
unordered_map<int, int> count;
count[0] = 1;
int preSum = 0, res = 0;
for (int x : nums) {
    preSum += x;
    if (count.count(preSum - k)) res += count[preSum - k];
    count[preSum]++;
}
```

### 模板 5：滑动窗口 + 哈希集合（去重动态区间）
* **适用场景**：求无重复元素的最长子串/子数组。右指针 `right` 不断扩张，一旦新元素已在 `unordered_set` 中，左指针 `left` 持续收缩并擦除元素直到消除重复。

### 模板 6：原地哈希（负号标记法，O(1) 空间）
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

### 模板 7：摩尔投票法（Boyer-Moore Voting，O(1) 空间）
* **适用场景**：寻找数组中出现次数**严格大于 $\lfloor N/2 \rfloor$** 的绝对众数。
* **核心口诀**：**同归于尽消耗法**——遇到相同阵营票数 `+1`，不同阵营票数 `-1`，票数归零就换下一位候选人，最后留下的必然是绝对众数。

---

## 二、 模块一：基础哈希计数与字符映射（242、387、49、290、2301）

### 1. [LeetCode 242] 有效的字母异位词
* **题意**：给定两个字符串 `s` 和 `t`，编写一个函数来判断 `t` 是否是 `s` 的字母异位词（字母种类与出现次数完全相同）。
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
* **题意**：给定一个字符串 `s`，找到它的第一个不重复的字符，并返回它的索引。如果不存在，则返回 `-1`。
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
* **题意**：给你一个字符串数组 `strs`，请你将字母异位词组合在一起，可以按任意顺序返回结果列表。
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
* **题意**：给定一种规律 `pattern` 和一个以空格分隔单词的字符串 `s`，判断 `s` 是否遵循相同的规律（字母与单词之间存在双向唯一对应关系）。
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

### 5. [LeetCode 2301] 替换字符后匹配（定长 ASCII 二维布尔哈希表）
* **题意**：给你两个字符串 `s` 和 `sub`，以及一个字符替换规则列表 `mappings`（可将 `sub` 中任意字符 `old_i` 替换为 `new_i`，每个位置最多替换一次）。判断能否通过替换使 `sub` 成为 `s` 的子串。
* **思路**：
  * 字符集范围为标准 ASCII（`0 ~ 127`），直接开 `bool ok[128][128]` 作为二维直接定址哈希表，实现 $O(1)$ 查询字符 `a` 能否变成字符 `b`。
  * **关键初始化**：每个字符不替换时默认匹配自身，因此必须先初始化对角线 `ok[i][i] = true`，再将 `mappings` 中的单向映射置为 `true`，最后滑动枚举 `s` 的所有长度为 `m` 的子串逐位校验。
* **完整代码**：
```cpp
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool ok[128][128] = {false};
        for (int i = 0; i < 128; i++) {
            ok[i][i] = true; // 字符本身默认可匹配自身
        }
        for (auto& p : mappings) {
            ok[p[0]][p[1]] = true; // 单向替换规则
        }

        int n = s.size(), m = sub.size();
        for (int i = 0; i <= n - m; i++) {
            bool match = true;
            for (int j = 0; j < m; j++) {
                if (!ok[sub[j]][s[i + j]]) {
                    match = false;
                    break;
                }
            }
            if (match) return true;
        }
        return false;
    }
};
```

---

## 三、 模块二：哈希集合与结构设计（128、138、380）

### 6. [LeetCode 128] 最长连续序列
* **题意**：给定一个未排序的整数数组 `nums`，找出数字连续的最长序列（不要求序列元素在原数组中连续）的长度，要求时间复杂度为 $O(N)$。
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

### 7. [LeetCode 138] 随机链表的复制
* **题意**：给你一个长度为 `n` 的链表，每个节点包含一个额外增加的随机指针 `random`（指向链表中任意节点或空节点），构造这个链表的深拷贝。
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

### 8. [LeetCode 380] O(1) 时间插入、删除和获取随机元素
* **题意**：实现 `RandomizedSet` 类，支持在平均 $O(1)$ 时间复杂度下执行 `insert(val)`、`remove(val)` 和等概率返回随机元素 `getRandom()`。
* **思路**：`vector` 支持 $O(1)$ 随机访问和尾部删改，`unordered_map<val, index>` 支持 $O(1)$ 查找元素位置。删除元素时，将 `vector` **最后一个元素覆盖到被删除元素的位置**，更新映射后 `pop_back()`，即可避免数组中间删除导致的 $O(N)$ 搬移。
* **完整代码**：
```cpp
class RandomizedSet {
public:
    unordered_map<int, int> temp; // <数值, 在 arr 中的下标>
    vector<int> arr;              // 存储所有数值

    RandomizedSet() {}
    
    bool insert(int val) {
        if (temp.count(val)) return false;
        temp[val] = arr.size(); // push_back 前的 size() 正好是新元素的下标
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

## 四、 模块三：前缀和与滑动窗口结合哈希（560、3）

### 9. [LeetCode 560] 和为 K 的子数组（前缀和 + 哈希频次表）
* **题意**：给你一个整数数组 `nums`（可能包含正数、负数和 `0`）和一个整数 `k`，请你统计并返回该数组中和为 `k` 的连续子数组的个数。
* **思路**：
  * 由于数组中有负数，窗口扩张时和不一定单调递增，**不能用双指针滑动窗口**，必须改用**前缀和 + 哈希表**。
  * 维护前缀和 `preSum[i]`，若在 `i` 之前存在某个前缀和等于 `need = preSum[i] - k`，则两者之间的子数组之和恰好为 `k`。用 `unordered_map<int, int> count` 记录每个前缀和出现的次数，初始化 `count[0] = 1`。
* **完整代码**：
```cpp
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> preSum(n + 1, 0);
        unordered_map<int, int> count;
        count[0] = 1; // 空前缀和为 0，出现 1 次
        int res = 0;
        for (int i = 1; i <= n; i++) {
            preSum[i] = preSum[i - 1] + nums[i - 1];
            int need = preSum[i] - k;
            if (count.find(need) != count.end()) {
                res += count[need];
            }
            count[preSum[i]]++;
        }
        return res;
    }
};
```

### 10. [LeetCode 3] 无重复字符的最长子串（滑动窗口 + `unordered_set`）
* **题意**：给定一个字符串 `s`，请你找出其中不含有重复字符的**最长子串**的长度。
* **思路**：维护左闭右闭动态窗口 `[left, right]`，并用 `unordered_set<char> win` 实时存储窗口内的所有字符。每当右指针 `right` 遇到 `win.count(s[right])` 重复时，不断从左侧移除 `s[left]` 并 `left++`，直到重复字符被移出窗口，再将 `s[right]` 插入集合并更新最大长度 `right - left + 1`。
* **完整代码**：
```cpp
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> win;
        int res = 0, left = 0;
        for (int right = 0; right < s.size(); right++) {
            while (win.count(s[right])) {
                win.erase(s[left]);
                left++;
            }
            win.insert(s[right]);
            res = max(res, right - left + 1);
        }
        return res;
    }
};
```

---

## 五、 模块四：O(1) 空间神技（169、645、41）

### 11. [LeetCode 169] 多数元素（摩尔投票法）
* **题意**：给定一个大小为 `n` 的数组 `nums`，返回其中的多数元素（在数组中出现次数**大于** $\lfloor n/2 \rfloor$ 的元素），要求 $O(1)$ 空间复杂度。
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

### 12. [LeetCode 645] 错误的集合（原地哈希入门）
* **题意**：集合 `s` 包含从 `1` 到 `n` 的整数，因数据错误导致其中某一个数字重复出现，另一个数字丢失。请你找出重复出现的整数和丢失的整数。
* **思路**：遍历数组取 `index = abs(nums[i])`，检查 `nums[index - 1]`：如果已经是负数，说明 `index` 之前出现过（即重复数字）；否则将其乘 `-1` 标记。第二遍遍历找唯一仍为正数的位置 `i`，`i + 1` 即为缺失数字。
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

### 13. [LeetCode 41] 缺失的第一个正数（原地哈希进阶 / Hard）
* **题意**：给你一个未排序的整数数组 `nums`，请你找出其中没有出现的最小的正整数。要求实现时间复杂度为 $O(N)$ 并且只使用常数级别 $O(1)$ 额外空间。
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

## 六、 高频避坑指南

1. **原地哈希必用 `abs()` 和 `-abs()`**：
   * 读取当前值作为下标时必须套 `abs(nums[i])`，因为它可能已经被前面的数字修改成负数了。
   * 标记目标位置时，如果数组中允许重复数字（如第 41 题），不能写 `*=-1`（否则出现偶数次会变回正数），必须写 `= -abs(...)` 强制置负。
2. **前缀和 + 哈希（560 题）必须初始化 `count[0] = 1`**：
   * 当子数组恰好从下标 `0` 开始时，`preSum[i] == k`，此时 `need = preSum[i] - k = 0`，若没有提前记录 `count[0] = 1` 就会漏统计该子数组。
3. **380 题删除时的覆盖顺序**：
   * 必须先执行 `arr[index] = last; temp[last] = index;`，再执行 `arr.pop_back(); temp.erase(val);`。如果待删元素恰好就是 `arr` 的最后一个元素，先更新再 `erase(val)` 依然能完美正确处理，无需额外特判。
4. **128 题遍历 `unordered_set` 而非原数组 `nums`**：
   * 如果原数组有大量重复元素（如 `[1, 1, 1, ..., 1]`），遍历 `nums` 会导致重复计算起点；直接遍历去重后的 `st` 可以避免重复无效操作。