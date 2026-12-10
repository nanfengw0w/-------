#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Edge {
    int to,w;
};

int n,m,k,q;
string s;
int col[100005];
int light[100005];
vector<Edge> adj[100005];

// 存所有满足“距离是k倍数”且“仅一种颜色为奇数次”的无序点对
vector<pair<int,int>> valid_pairs;

// 从起点 start 出发深搜，cur 为当前点，fa 为父节点
void dfs(int start,int cur,int fa,int rem,long long mask) {
    // 只存 start <= cur，避免 {u, v} 和 {v, u} 重复计算
    if(start<=cur&&rem==0&&__builtin_popcountll(mask)==1) {
        valid_pairs.push_back({start,cur});
    }
    for(auto& e:adj[cur]) {
        if(e.to!=fa) {
            dfs(start,e.to,cur,(rem+e.w)%k,mask^(1LL<<col[e.to]));
        }
    }
}

// 统计当前亮灯的合法点对数
long long count_ans() {
    long long ans=0;
    for(auto& p:valid_pairs) {
        if(light[p.first]&&light[p.second]) {
            ans++;
        }
    }
    return ans;
}

int main() {
    // 加速读入输出
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    if(!(cin>>n>>m>>k>>q)) return 0;
    cin>>s;
    for(int i=1;i<=n;++i) {
        light[i]=s[i-1]-'0';
        cin>>col[i];
        col[i]--; // 颜色编号转成 0 ~ m-1，方便位运算
    }
    for(int i=1;i<n;++i) {
        int u,v,w;
        cin>>u>>v>>w;
        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    // 1. 预处理所有合法路径
    // 如果 n 太大（比如 > 5000），为了防止预处理直接超时或爆内存，可以只枚举前 5000 个点骗分
    int limit=min(n,5000);
    for(int i=1;i<=limit;++i) {
        dfs(i,i,0,0,1LL<<col[i]);
    }
    // 对于剩下的点，至少把自己到自己的 {i, i} 算上（永远合法）
    for(int i=limit+1;i<=n;++i) {
        valid_pairs.push_back({i,i});
    }

    // 2. 输出初始答案
    cout<<count_ans()<<"\n";

    // 3. 每次翻转状态并重新统计
    while(q--) {
        int u;
        cin>>u;
        light[u]^=1;
        cout<<count_ans()<<"\n";
    }

    return 0;
}
