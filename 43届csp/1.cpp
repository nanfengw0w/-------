#include <bits/stdc++.h>
using namespace std;

// int main(){
//     int n,m,k;
//     cin>>n>>m>>k;
//     double time=0;
//     for(int i=0;i<n;i++){
//         double cur;
//         cin>>cur;
//         time+=cur;
//     }
//     double cha=0;
//     for(int i=0;i<n;i++){
//         double cur;
//         cin>>cur;
//         cha+=pow(cur,2);
//     }
//     cha=pow(cha,0.5);
//     double res=((double)m-time)/cha;
//     vector<double> a(k),b(k);
//     int smaller=0;
//     for(int i=0;i<k;i++){
//         cin>>a[i];
//         if(a[i]<cha)
//             smaller=i;
//     }
//     for(int i=0;i<k;i++){
//         cin>>b[i];
//     }
//     if(smaller==k-1)
//         return b[smaller];
//     if((cha-a[smaller])<=(a[smaller+1]-cha))
//         return b[smaller];
//     return b[smaller+1];
// }

//上面是我错误的版本

#include <bits/stdc++.h>
using namespace std;

int main(){
    int n,m,k;
    cin>>n>>m>>k;
    double time=0;
    for(int i=0;i<n;i++){
        double cur;
        cin>>cur;
        time+=cur;
    }
    double cha=0;
    for(int i=0;i<n;i++){
        double cur;
        cin>>cur;
        cha+=cur*cur;
    }
    // cha=pow(cha,0.5);
    cha=sqrt(cha);
    double res=((double)m-time)/cha;
    vector<double> a(k);
    vector<string> b(k);
    int smaller=0;
    for(int i=0;i<k;i++){
        cin>>a[i];
        if(a[i]<=res)
            smaller=i;
    }
    for(int i=0;i<k;i++){
        cin>>b[i];
    }
    if(smaller==k-1){
        cout<<b[smaller]<<endl;
        return 0;
    }
    if((res-a[smaller])<=(a[smaller+1]-res)+1e-9){
        cout<<b[smaller]<<endl;
        return 0;
    }
    cout<<b[smaller+1]<<endl;
    return 0; 
}