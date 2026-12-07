#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<string> res;
    vector<string>  track;
public:
    vector<string> restoreIpAddresses(string s) {
        backtrack(s,0);
        return res;
    }
    void backtrack(const string&s,int index){
        if(track.size()==4){
            if(index==s.size()){
                res.push_back(track[0]+'.'+track[1]+'.'+track[2]+'.'+track[3]);
            }
            return;
        }
        for(int i=index;i<s.size()&&i<index+3;i++){
            if(flag(s,index,i)){
                track.push_back(s.substr(index,i-index+1));
                backtrack(s,i+1);
                track.pop_back();
            }
        }
    }
    bool flag(const string& s,int left,int right){
        if (right>left &&s[left] == '0') {
            return false;
        }
        int num=0;
        for(int i = left; i <= right; i++){
            num=num*10+(s[i]-'0');
            if(num>255){
                return false;
            }
        }
        return true;
    }
};