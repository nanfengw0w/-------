#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int firstUniqChar(string s) {
        vector<int> nums(26,0);
        for(int i=0;i<s.length();i++){
            nums[s[i]-'a']++;
        }
        for(int i=0;i<s.length();i++){
            int index=s[i]-'a';
            if(nums[index]==1)
                return i;
        }
        return -1;
    }
};