#include <bits/stdc++.h>
using namespace std;

class Trie {
    struct Node{
        bool isEnd=false;
        Node* children[26]={nullptr};
    };
    Node* root;
    Node* findPrefix(const string& s){
        Node* cur=root;
        for(char c:s){
            int idx=c-'a';
            if(!cur->children[idx]) return nullptr;
            cur=cur->children[idx];
        }
        return cur;
    }
    
public:
    Trie() {
        root=new Node();
    }
    
    void insert(string word) {
        Node* cur=root;
        for(char c:word){
            int idx=c-'a';
            if(!cur->children[idx]){
                cur->children[idx]=new Node();
            }
            cur=cur->children[idx];
        }
        cur->isEnd=true;
    }
    
    bool search(string word) {
        Node* node=findPrefix(word);
        return node!=nullptr&&node->isEnd;
    }
    
    bool startsWith(string prefix) {
        return findPrefix(prefix)!=nullptr;
    }
};

