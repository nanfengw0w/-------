#include <bits/stdc++.h>
using namespace std;

class MedianFinder {
private:
    priority_queue<int,vector<int>,less<int>> big;//大顶堆装更小的一半，1，2，3
    priority_queue<int,vector<int>,greater<int>> small;//装更大的一半，4，5，6
public:
    MedianFinder() {
        
    }
    
    void addNum(int num) {
        if(big.size()==small.size()){
            small.push(num);
            big.push(small.top());
            small.pop();
        }else{
            big.push(num);
            small.push(big.top());
            big.pop();
        }
    }
    
    double findMedian() {
        if (big.size() > small.size()) {
            return big.top();
        }
        return (big.top() + small.top()) / 2.0;
    }
};
