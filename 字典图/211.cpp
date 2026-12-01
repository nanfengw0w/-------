#include <bits/stdc++.h>
using namespace std;

class WordDictionary {
    struct Node{
        bool isEnd=false;
        Node* children[26]={nullptr};
    };
    Node* root;
    
    bool deepsearch(Node* cur,const string& word,int index){
        if(!cur) return false;
        if(index==word.size())
            return cur->isEnd;
        char c=word[index];
        if(c=='.'){
            for(int i=0;i<26;i++){
                if(cur->children[i]!=nullptr&&deepsearch(cur->children[i],word,index+1))
                    return true;//任意一条路匹配成功即可
            }
            return false;//所有的都不成功
        }else{
            if(cur->children[c-'a']==nullptr)
                return false;

            return  deepsearch(cur->children[c-'a'],word,index+1);
        }
    }
public:
    WordDictionary() {
        root=new Node();
    }
    
    void addWord(string word) {
        Node* cur=root;
        for(char c:word){
            int index=c-'a';
            if(!cur->children[index])
                cur->children[index]=new Node();
            cur=cur->children[index];
        }
        cur->isEnd=true;
    }
    
    bool search(string word) {
        return deepsearch(root,word,0);
    }
};

