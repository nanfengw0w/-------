#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<string>> res;
    vector<string> track;
public:
    vector<vector<string>> partition(string s) {
        backtrack(s,0);
        return res;
    }
    void backtrack(const string&s,int startIndex){
        if(startIndex==s.size()){
            res.push_back(track);
            return;
        }
        for(int i=startIndex;i<s.size();i++){
            if(isPalindrome(s,startIndex,i)){
                track.push_back(s.substr(startIndex,i-startIndex+1));
                backtrack(s,i+1);
                track.pop_back();
            }
        }
    }
    bool isPalindrome(const string& s, int left, int right) {
        while (left<right) {
            if (s[left]!=s[right]) {
                return false;
            }
            left++;
            right--;
        }
        return true;
    }
};