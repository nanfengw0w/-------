#include <bits/stdc++.h>
using namespace std;

// class Solution {
// public:
//     int firstMissingPositive(vector<int>& nums) {
//         sort(nums.begin(),nums.end());
//         int current=1;
//         int i;
//         for(i=0;i<nums.size();i++){
//             if(nums[i]<=0)
//                 continue;
//             break;
//         }
//         for(;i<nums.size();i++){
//             if(nums[i]==current)
//                 current++;
//             else if(nums[i]<current){
                
//             }else{
//                 return current;
//             }
//         }
//         return current;
//     }
// };


//上面的方法是比较简单的我自己想的方法
//原地哈希

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        int n=nums.size();
        for(int i=0;i<n;i++){
            if(nums[i]<=0||nums[i]>n)
                nums[i]=n+1;
        }//把无用的数记为n+1

        for(int i=0;i<n;i++){
            int index=abs(nums[i]);
            // if((index==n+1)||(nums[index-1]<0))
            //     continue;
            // nums[index-1]*=-1;
            if(index <= n){
                nums[index-1] = -abs(nums[index-1]);
            }
        }
        for(int i=0;i<n;i++){
            if(nums[i]>0)
                return i+1;
        }
        return n+1;
    }
};