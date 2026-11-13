#include <bits/stdc++.h>
using namespace std;

class RandomizedSet {
public:
    unordered_map<int,int> temp;//<数值,数值对应的arr里的序号>
    vector<int> arr;//arr[序号]=数值
    RandomizedSet() {
        
    }
    
    bool insert(int val) {
        if(temp.count(val))
            return false;
        temp[val]=arr.size()-1;
        arr.push_back(val);
        return true;
    }
    
    bool remove(int val) {
        if(temp.count(val)){
            int index=temp[val];//要删除的数值对应的序号
            int last=arr.back();//将arr最后一个元素换位到要删除的位置

            arr[index]=last;//最后一个元素对应的数值
            temp[last]=index;
            arr.pop_back();
            temp.erase(val);

            return true;
        }
        return false;
    }
    
    int getRandom() {
        
        return arr[rand()%arr.size()];
    }
};