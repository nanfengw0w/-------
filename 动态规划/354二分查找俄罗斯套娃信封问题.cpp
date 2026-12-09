#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    struct Cmp{
        bool operator()(const vector<int>& a,const vector<int>& b){
            if(a[0]==b[0]) return a[1]>b[1];
            return a[0]<b[0];
        }
    };
    
    int maxEnvelopes(vector<vector<int>>& envelopes) {
        sort(envelopes.begin(),envelopes.end(),Cmp());
        vector<int> tails;
        for(const auto&env:envelopes){
            int h=env[1];
            auto it=lower_bound(tails.begin(),tails.end(),h);
            if(it==tails.end()){
                tails.push_back(h);
            }else{
                *it=h;
            }
        }
        return tails.size();
    }
};

// 按宽度排序后，下一步我们直接把宽度“扔掉”，只对高度数组求最长严格递增子序列（LIS）。

// 直观对比：
// 假设有 [3, 3] 和 [3, 4] 两个同宽信封错误做法
// （同宽按高度正序）：排列为 [3, 3], [3, 4] 
// 提取高度序列为 [3, 4]。
// 求 LIS 时，3 < 4 满足严格递增，算法会把两个信封同时选中（得出长度为 2）。
// 但实际上它们宽度都是 3，根本套不进去。
// 正确做法（同宽按高度倒序）：排列为 [3, 4], [3, 3]
//  提取高度序列为 [4, 3]。求 LIS 时，4 > 3 是递减的，算法不可能同时选中两个，
//  只能二选一（得出长度为 1），彻底规避了同宽误嵌套的 Bug。