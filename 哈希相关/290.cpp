#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool wordPattern(string pattern, string s) {

        vector<string> words;

        int start=0;
        while(start<s.size()){
            int pos=s.find(' ',start);
            if(pos==string::npos){
                words.push_back(s.substr(start));
                break;
            }
            words.push_back(s.substr(start,pos-start));
            start=pos+1;
        }
        if(pattern.size() != words.size())
            return false;

        unordered_map<char,string> st1;//字母->单词
        unordered_map<string,char> st2;//单词->字母

        for(int i=0;i<pattern.size();i++){
            char c=pattern[i];
            string w=words[i];
            if(st1.count(c)&&st1[c]!=w)
                return false;
            if(st2.count(w)&&st2[w]!=c)
                return false;
            st1[c]=w;
            st2[w]=c;
        }
        return true;
    }
};