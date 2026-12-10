#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        unordered_set<char> win;
        int res=0,left=0;
        for(int right=0;right<s.size();right++){
            while(win.count(s[right])){
                win.erase(s[left]);
                left++;
            }
            win.insert(s[right]);
            res=max(res,right-left+1);
        }
        return res;
    }
};