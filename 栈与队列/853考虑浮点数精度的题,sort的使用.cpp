#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n=position.size();

        vector<pair<int,double>> cars(n);//<初始位置，到达终点所需时间>

        for(int i=0;i<n;i++){
            cars[i]={
                position[i],
                (double)(target-position[i])/speed[i]
            };
        }

        sort(cars.begin(),cars.end(),greater<pair<int,double>>());
        stack<double> st;
        for(int i=0;i<n;i++){
            double time=cars[i].second;
            if(st.empty()||time>st.top()){
                st.push(time);
            }
        }
        return st.size();
    }
};