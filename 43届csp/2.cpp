#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    double q;
    cin>>n>>m>>q;
    vector<int> v(n),w(n);
    for(int i=0;i<n;i++){
        cin>>v[i];
    }
    for(int i=0;i<n;i++){
        double s;
        cin>>s;
        int si=round(s*10);//四舍五入
        w[i]=si*si;
    }
    long long Q=round(q*1000);
    int W=(m*m*100000000LL)/(Q*Q);

    vector<int> dp(W+1,0);
    for(int i=0;i<n;i++){
        for(int j=W;j>=w[i];j--){
            dp[j]=max(dp[j],dp[j-w[i]]+v[i]);
        }
    }
    cout<<dp[W]<<endl;
    return 0;
}