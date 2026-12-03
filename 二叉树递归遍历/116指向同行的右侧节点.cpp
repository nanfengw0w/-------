#include<bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};


// class Solution {
// public:
//     Node* connect(Node* root) {
//         if(!root) return nullptr;
//         queue<Node*> q;
//         q.push(root);
//         while(!q.empty()){
//             int sz=q.size();
//             for(int i=0;i<sz;i++){
//                 Node* cur=q.front();
//                 q.pop();
//                 if(i<sz-1)  cur->next=q.front();
//                 if(cur->left)   q.push(cur->left);
//                 if(cur->right) q.push(cur->right);
//             }
//         }
//         return root;
//     }
// };

// class Solution {
// public:
//     Node* connect(Node* root) {
//         if(!root) return nullptr;
//         Node* BestLeft=root;
//         while(BestLeft->left){//只要下一层存在
//             Node* cur=BestLeft;
//             while(cur){
//                 cur->left->next=cur->right;
//                 if(cur->next) cur->right->next=cur->next->left;
//                 cur=cur->next;
//             }
//             BestLeft=BestLeft->left;
//         }
//         return root;
//     }
// };


class Solution {
public:
    Node* connect(Node* root) {
        if(root==nullptr)
            return nullptr;
        traverse(root->left,root->right);
        return root;
    }
    void traverse(Node* a,Node* b){
        if(a==nullptr||b==nullptr)
            return;
        a->next=b;
        traverse(a->left,a->right);
        traverse(a->right,b->left);
        traverse(b->left,b->right);
    }
};