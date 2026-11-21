#include <bits/stdc++.h>
using namespace std;

class KthLargest {
private:
    priority_queue<int,vector<int>,greater<>> pq;//小顶堆，维护这个大小为k
    int k;
public:
    KthLargest(int k, vector<int>& nums) {
        this->k=k;
        for(int num:nums){
            add(num);
        }
    }
    
    int add(int val) {
        if(pq.size()<k){
            pq.push(val);
        }else if(val>pq.top()){
            pq.pop();
            pq.push(val);
        }
        return pq.top();
    }
};
