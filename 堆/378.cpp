#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    struct Node{
        int i;
        int j;
        int val;
    };
    struct Cmp{
        bool operator()(const Node& a,const Node& b){
            return a.val>b.val;
        }
    };
    int kthSmallest(vector<vector<int>>& matrix, int k) {
        int n=matrix.size();
        priority_queue<Node,vector<Node>,Cmp> pq;
        for(int i=0;i<min(n,k);i++){
            pq.push({i,0,matrix[i][0]});
            // pq.push(Node{i, 0, matrix[i][0]});
        }
        while(k>0){
            auto cur=pq.top();
            pq.pop();
            int j=cur.j+1;
            if(j<n){
                pq.push({cur.i,j,matrix[cur.i][j]});
            }
            k--;
        }
        return pq.top().val;
    }
};