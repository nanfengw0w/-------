#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<string> res;
    vector<string> temp = {"abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    string track;
public:
    vector<string> letterCombinations(string digits) {
        if (digits.empty()) {
            return res;
        }
        backtrack(digits,0);
        return res;
    }
    void backtrack(string& s,int index){
        if(index==s.size()){
            res.push_back(track);
            return;
        }
        int cur=s[index]-'0'-2;
        for(int j=0;j<temp[cur].size();j++){
            track.push_back(temp[cur][j]);
            backtrack(s,index+1);
            track.pop_back();
        }
    }
};