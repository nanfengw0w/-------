#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};


class Solution {
public:
    Node* cloneGraph(Node* node) {
        if(!node)
            return nullptr;
        unordered_map<Node*,Node*> mp;//原节点->克隆节点
        mp[node]=new Node(node->val);

        queue<Node*> q;
        q.push(node);

        while(!q.empty()){
            Node* cur=q.front();
            q.pop();
            for(Node* CurNode:cur->neighbors){
                if(!mp.count(CurNode)){
                    mp[CurNode]=new Node(CurNode->val);
                    q.push(CurNode);
                }
                mp[cur]->neighbors.push_back(mp[CurNode]);
            }
        }
        return mp[node];
    }
};