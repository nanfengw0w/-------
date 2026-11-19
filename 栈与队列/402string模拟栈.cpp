#include <bits/stdc++.h>
using namespace std;

// class Solution {
// public:
//     string removeKdigits(string num, int k) {
//         stack<char> st;
//         for(int i=0;i<num.length();i++){
//             while(!st.empty()&&st.top()>num[i]&&k>0){
//                 st.pop();
//                 k--;
//             }
//             st.push(num[i]);
//         }
//         while(!st.empty()&&k>0){
//             st.pop();
//             k--;
//         }
//         string ans="";
//         while(!st.empty()){
//             ans+=st.top();
//             st.pop();
//         }
//         reverse(ans.begin(),ans.end());
//         int idx = 0;
//         while (idx < ans.size() && ans[idx] == '0') {
//             idx++;
//         }
//         ans=ans.substr(idx);

//         return ans.empty() ? "0" : ans;
//     }
// };

//上面是常规方法
class Solution {
public:
    string removeKdigits(string num, int k) {
        string ans;
        for(char c:num){
            while(!ans.empty()&&ans.back()>c&&k>0){
                ans.pop_back();
                k--;
            }
            if(ans.empty()&&c=='0')
                continue;
            ans.push_back(c);
        }
        while(!ans.empty()&&k>0){
            ans.pop_back();
            k--;
        }
        return ans.empty()?"0":ans;
    }
};