#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string,vector<string>> keyToArr;
        for(auto& cur:strs){
            string key=cur;
            sort(key.begin(),key.end());
            keyToArr[key].push_back(cur);
        }
        vector<vector<string>> res;
        for(auto& current:keyToArr){
            res.push_back(current.second);
        }
        return res;
    }
};