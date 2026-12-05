#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<int>> res;
    vector<int> path;
public:
    vector<vector<int>> combine(int n, int k) {
        backtrack(n,1,k);
        return res;
    }
    void backtrack(int n,int start,int k){
        if(path.size()==k){
            res.push_back(path);
            return;
        }
        for(int i=start;i<=n-(k-path.size())+1;i++){
            path.push_back(i);
            backtrack(n,i+1,k);
            path.pop_back();
        }
    }
};


// class Solution {
// public:
//     vector<vector<int>> combine(int n, int k) {
//         vector<vector<int>> res;
//         // 构造掩码：前 k 个是 1，后面 n - k 个是 0（字典序最大的排列）
//         vector<int> mask(n, 0);
//         fill(mask.begin(), mask.begin() + k, 1);

//         do {
//             vector<int> path;
//             for (int i = 0; i < n; ++i) {
//                 if (mask[i]) path.push_back(i + 1);
//             }
//             res.push_back(path);
//         } while (prev_permutation(mask.begin(), mask.end())); // 不断生成下一个字典序排列

//         return res;
//     }
// };


// next_permutation / prev_permutation 到底在干什么？
// 把数组里的数字拼起来比大小，就是字典序。比如用两个 0 和两个 1 排成一排，从“最小”到“最大”一共有 6 种排法：
// 0011 → 0101 → 0110 → 1001 → 1010 → 1100

// 每次调用 next_permutation(mask.begin(), mask.end())，它会同时做两件事：

// 原地修改数组：把 mask 变成字典序里的下一种排法（比如从 [0, 0, 1, 1] 变成 [0, 1, 0, 1]）。

// 返回 true 或 false：如果后面还有新排法，返回 true；如果当前已经是最大的 [1, 1, 0, 0]，变不出新花样了，就返回 false。