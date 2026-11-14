// 核心思想：利用数组元素的正负性标记数字是否出现过，不需要额外开辟空间。

// 1. 第一次遍历：寻找重复数字
// - 当前数字取绝对值 abs(nums[i])，得到它对应的下标 index-1。
// - 如果 nums[index-1] 已经是负数，说明该数字之前出现过，记录为重复数字。
// - 否则，将 nums[index-1] 变为负数，标记该数字已经出现。
// 2. 第二次遍历：寻找缺失数字
// - 遍历数组，如果发现某个位置仍然是正数，说明对应的数字没有出现过。
// - 其对应的数字就是 i+1，记录为缺失数字。


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n=nums.size();
        int chongfu,queshi;
        for(int i=0;i<n;i++){
            int index=abs(nums[i]);//当前索引
            if(nums[index-1]<0)
                chongfu=index;
            else
                nums[index-1]*=-1;
        }
        for(int i=0;i<n;i++){
            if(nums[i]>0){
                queshi=i+1;
                break;
            }
        }
        return vector<int>{chongfu,queshi};
    }
};