#include <bits/stdc++.h>
using namespace std;

// class Solution {
// private:
//     vector<int> todo;
// public:
//     int numTrees(int n) {
//         //如果有五个节点,以中间的节点为例，左子树有俩节点，右子树有俩节点
//         //总共2*2种
//         if (todo.empty()) todo.resize(n + 1, 0); // 第一次进来时初始化大小
//         if(n==1||n==0)
//             return 1;
//         if (todo[n] != 0) return todo[n];
//         int res=0;
//         for(int i=1;i<=n;i++){
//             //表示第i个节点为根节点
//             res+=numTrees(i-1)*numTrees(n-i);
//         }
//         return todo[n]=res;
//     }
// };

//我去好优雅的写法

class Solution {
public:
    int numTrees(int n) {
        vector<int> dp(n+1,0);
        dp[0]=1;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=i;j++){
                dp[i]+=dp[j-1]*dp[i-j];
            }
        }
        return dp[n];
    }
};