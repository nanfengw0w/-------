#include <bits/stdc++.h>
using namespace std;

// class Solution {
// public:
//     int majorityElement(vector<int>& nums) {
//         int n=nums.size();
//         unordered_map<int,int> mp;//<数值,次数>
//         for(int i=0;i<n;i++){
//             mp[nums[i]]++;
//             if(mp[nums[i]]>n/2) return nums[i];
//         }
//         return 0;
//     }
// };

class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int current=0;
        int count=0;//当前票数
        for(int i=0;i<nums.size();i++){
            if(count==0){
                current=nums[i];
            }
            if(nums[i] == current) {
                count++;
            } else {
                count--;
            }
        }
        return current;
    }
};