#include <bits/stdc++.h>
using namespace std;

class StockSpanner {
private:
    stack<pair<int,int>> st;//<价格，跨度>
public:
    StockSpanner() {
    
    }
    
    int next(int price) {
        int res=1;
        while(!st.empty()&&st.top().first<=price){
            res+=st.top().second;
            st.pop();
        }
        st.push({price,res});
        return res;
    }
};
