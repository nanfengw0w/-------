#include <bits/stdc++.h>
using namespace std;


class Solution {
    vector<int> memo;
public:
    int fib(int n) {
        memo.assign(n,-1);
        return dp(n);
    }
    int dp(int n){
        if(n==0||n==1)
            return n;
        if(memo[n]!=-1)
            return memo[n];
        memo[n]=dp(n-1)+dp(n-2);
        return memo[n];
    }
};

// class Solution {
// public:
//     int fib(int n) {
//         if(n==0||n==1)
//             return n;
//         return fib(n-1)+fib(n-2);
//     }
// };


class Solution {
public:
    int fib(int n) {
        if(n==0||n==1)
            return n;
        vector<int> dp(n+1,0);
        dp[0]=0;
        dp[1]=1;
        for(int i=2;i<=n;i++){
            dp[i]=dp[i-1]+dp[i-2];
        }
        return dp[n];
    }
};

class Solution {
public:
    int fib(int n) {
        if(n==0||n==1)
            return n;
        int first=0,second=1;
        for(int i=2;i<=n;i++){
            int cur=first+second;
            first=second;
            second=cur;
        }
        return second;
    }
};