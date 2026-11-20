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


// class Solution {
// public:
//     int minDepth(TreeNode* root) {
//         if(root==nullptr)
//             return 0;
//         if(root->left==nullptr) return minDepth(root->right)+1;
//         if(root->right==nullptr) return minDepth(root->left)+1;
//         return min(minDepth(root->left),minDepth(root->right))+1;
//     }
// };

class Solution {
public:
    int minDepth(TreeNode* root) {
        if(root==nullptr)
            return 0;
        int deep=0;
        queue<TreeNode*> qe;
        qe.push(root);
        while(!qe.empty()){
            deep++;
            int leverSize=qe.size();
            for(int i=0;i<leverSize;i++){
                auto cur=qe.front();
                if(cur->left==nullptr&&cur->right==nullptr)
                    return deep;
                if(cur->left!=nullptr)
                    qe.push(cur->left);
                if(cur->right!=nullptr)
                    qe.push(cur->right);
                qe.pop();
            }
        }
        return deep; 
    }
};