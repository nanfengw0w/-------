#include <bits/stdc++.h>
using namespace std;

class Solution {
    static constexpr int MOD = 1e9 + 7;

    long long qpow(long long base, int exp) {
        long long res = 1;
        while (exp > 0) {
            if (exp & 1) {
                res = res * base % MOD;
            }
            base = base * base % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int countValidStrings(int n, int k) {
        long long ans = qpow(26, k) * qpow(25, n - k) % MOD;
        return static_cast<int>(ans);
    }
};