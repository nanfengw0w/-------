#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n=heights.size();
        vector<int> h(n+2,0);
        for(int i=0;i<n;i++){
            h[i+1]=heights[i];
        }//在两端各加一个高度为0的哨兵
        stack<int> st;
        int res=0;
        for(int i=0;i<n+2;i++){
            while(!st.empty()&&h[st.top()]>h[i]){
                int height=h[st.top()];
                st.pop();
                int width=i -st.top()-1;
                res=max(res,height*width);
            }
            st.push(i);
        }
        return res;
    }
};


