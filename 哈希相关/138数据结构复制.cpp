#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};


class Solution {
public:
    Node* copyRandomList(Node* head) {
        unordered_map<Node*,Node*> originToClone;//<原始，对应的克隆>
        //第一次遍历，先把所有节点克隆出来
        for(Node* p=head;p!=nullptr;p=p->next){
            if(originToClone.find(p)==originToClone.end()){
                originToClone[p]=new Node(p->val);
            }
        }

        //第二次遍历
        for(Node* p=head;p!=nullptr;p=p->next){
            if(p->next!=nullptr)
                originToClone[p]->next=originToClone[p->next];
            if(p->random==nullptr)
                continue;
            originToClone[p]->random=originToClone[p->random];
        }
        return originToClone[head];
    }
};