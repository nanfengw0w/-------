#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode *a,*b;
        a=b=head;
        for(int i=0;i<k;i++){
            if(b==nullptr) return head;
            b=b->next;
        }
        ListNode* newHead=reverseK(a,k);
        a->next=reverseKGroup(b,k);
        return newHead;
    }
    ListNode* reverseK(ListNode* head, int k){
        ListNode* prev=nullptr;
        ListNode* cur=head;
        while(k--&&cur!=nullptr){
            ListNode* next=cur->next;
            cur->next=prev;
            prev=cur;
            cur=next;
        }
        return prev;
    }
};