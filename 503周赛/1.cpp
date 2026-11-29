#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int findMirrorException(vector<int>& nums) {
        unordered_set<int> us;
        for(int cur:nums){
            if(us.find(cur)==us.end()){
                us.insert(cur);
            }
        }
        for(int cur:us){
            int a=cur%10;
            int b=cur%100/10;
            int c=cur/100;
            if(c==0){
                if(b==0){
                    if(us.find(a)==us.end())
                        return cur;
                }else{
                    if(us.find(a*10+b)==us.end())
                        return cur;
                }
            }else{
                if(us.find(a*100+b*10+c)==us.end())
                    return cur;
            }
        }
        return -1;
    }
};