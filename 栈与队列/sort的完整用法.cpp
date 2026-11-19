#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int main(){
    // vector<int> nums={3,1,4,2};
    // sort(nums.begin(),nums.end(),[](int a,int b){
    //     return a>b;
    // });
    // for (int x : nums) {
    //     cout << x << " ";
    // }

    vector<vector<int>> intervals = {{1, 5}, {2, 3}, {4, 6}};
    sort(intervals.begin(),intervals.end(),
        [](vector<int>& first,vector<int>& second){
            return first[1]<second[1];
        }
    );
    for(auto x:intervals){
        cout<<x[1]<<" ";
    }

    vector<string> words = {"apple", "bat", "cat", "banana"};
    sort(words.begin(), words.end(), 
        [](const string& a, const string& b) {
            if (a.length() != b.length()) {
                return a.length() < b.length(); // 长度不同，短的在前
            }
            return a < b; // 长度相同，字典序小的在前（string 自带 < 比较字典序）
        }
    );
    return 0;
}