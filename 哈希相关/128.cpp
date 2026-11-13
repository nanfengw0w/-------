#include <bits/stdc++.h>
using namespace std;

// class Solution {
// public:
//     int longestConsecutive(vector<int>& nums) {
//         if(nums.empty()) return 0;
//         sort(nums.begin(),nums.end());
//         int last=nums[0],result=1,current=1;
//         for(int i=1;i<nums.size();i++){
//             if(nums[i] == last) continue;
//             if(nums[i]==(last+1))
//                 current++;
//             else{
//                 result=max(result,current);
//                 current=1;
//             }
//             last=nums[i];
//         }
//         result=max(result,current);
//         return result;
//     }
// };


class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        unordered_set<int> st(nums.begin(), nums.end());
        int result=0;
        for(int x:st){
            //if(st.count(x-1))
            if(st.find(x-1)!=st.end())
                continue;
            else{
                int current=x;
                int len=1;
                while(st.count(current+1)){
                    len++;
                    current++;
                }
                result=max(result,len);
            }
        }
        return result;
    }
};