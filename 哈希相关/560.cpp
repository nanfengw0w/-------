#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n=nums.size();
        vector<int> preSum(n+1,0);
        unordered_map<int,int> count;
        count[0]=1;
        int res=0;
        for(int i=1;i<=n;i++){
            preSum[i]=preSum[i-1]+nums[i-1];
            int need=preSum[i]-k;
            if(count.find(need)!=count.end()){
                res+=count[need];
            }
            count[preSum[i]]++;
        }
        return res;
    }
};