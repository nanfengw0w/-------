#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};


class Solution {
public:
    bool traversal(TreeNode* cur,TreeNode* min,TreeNode* max){
        if(cur==nullptr) return true;
        if(min!=nullptr&&cur->val<=min->val) return false;
        if(max!=nullptr&&cur->val>=max->val) return false;
        return traversal(cur->left,min,cur)&&traversal(cur->right,cur,max);
    }
    bool isValidBST(TreeNode* root) {
        return traversal(root,nullptr,nullptr);
    }
};