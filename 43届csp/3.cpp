#include <bits/stdc++.h>
using namespace std;

struct CPU {
    int q_id=0;          // 当前绑定的队列编号
    int run_task=0;      // 当前运行的任务编号，0 表示空闲
    long long end_t=-1;  // 当前任务的结束时间
    int run_dur=0;       // 本次时间片运行了多少毫秒
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n,m;
    long long T;
    cin>>n>>m>>T;
    vector<int> t(m+1);
    for(int j=1;j<=m;j++) cin>>t[j];
    
    vector<int> a(n+1);//任务对应的工作量
    vector<vector<bool>> pref(n+1,vector<bool>(m+1,false));//第i个任务对应偏好gpu
    vector<queue<int>> q(m+1);//和m个gpu对应的队列
    
    for(int i=1;i<=n;i++){
        int k;
        cin>>a[i]>>k;
        for(int p=0;p<k;p++){
            int x;
            cin>>x;
            pref[i][x]=true;
        }
        q[(i-1)%m+1].push(i);
    }
    
    vector<CPU> cpu(m+1);
    for(int j=1;j<=m;j++) cpu[j].q_id=j;
    
    vector<long long> st_t(n+1,-1),ed_t(n+1,-1);//每个任务开始和结束的时间
    int finished=0;
    long long cur_t=0;
    
    // 0 时刻先从初始队列取任务
    for(int j=1;j<=m;j++){
        int qi=cpu[j].q_id;
        if(!q[qi].empty()){
            int id=q[qi].front();
            q[qi].pop();
            cpu[j].run_task=id;
            if(st_t[id]==-1) st_t[id]=0;
            int dur=pref[id][j]?min(t[j],(a[id]+1)/2):min(t[j],a[id]);
            cpu[j].run_dur=dur;
            cpu[j].end_t=dur;
        }
    }
    
    while(finished<n){
        long long nxt_t=LLONG_MAX;
        for(int j=1;j<=m;j++){
            if(cpu[j].run_task!=0) nxt_t=min(nxt_t,cpu[j].end_t);
        }
        long long nxt_shift=(cur_t/T+1)*T;
        nxt_t=min(nxt_t,nxt_shift);
        cur_t=nxt_t;
        
        // 1. 放回：处理在 cur_t 结束的任务，未完成则放回移位前的对应队列
        for(int j=1;j<=m;j++){
            if(cpu[j].run_task!=0 && cpu[j].end_t==cur_t){
                int id=cpu[j].run_task;
                int work=pref[id][j]?cpu[j].run_dur*2:cpu[j].run_dur;
                a[id]=max(0,a[id]-work);
                if(a[id]==0){
                    ed_t[id]=cur_t;
                    finished++;
                }else{
                    q[cpu[j].q_id].push(id);
                }
                cpu[j].run_task=0;
                cpu[j].end_t=-1;
                cpu[j].run_dur=0;
            }
        }
        
        // 2. 移位：若 cur_t 是 T 的倍数，队列绑定整体左移
        if(cur_t%T==0){
            for(int j=1;j<=m;j++){
                cpu[j].q_id=cpu[j].q_id%m+1;
            }
        }
        
        // 3. 取出：所有空闲 CPU 从新绑定的队列队头取任务
        for(int j=1;j<=m;j++){
            if(cpu[j].run_task==0){
                int qi=cpu[j].q_id;
                if(!q[qi].empty()){
                    int id=q[qi].front();
                    q[qi].pop();
                    cpu[j].run_task=id;
                    if(st_t[id]==-1) st_t[id]=cur_t;
                    int dur=pref[id][j]?min(t[j],(a[id]+1)/2):min(t[j],a[id]);
                    cpu[j].run_dur=dur;
                    cpu[j].end_t=cur_t+dur;
                }
            }
        }
    }
    
    for(int i=1;i<=n;i++){
        cout<<(ed_t[i]-st_t[i])<<(i==n?"\n":" ");
    }
    return 0;
}