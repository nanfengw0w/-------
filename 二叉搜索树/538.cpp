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
    int build(TreeNode* root,int &sum){
        if(root==nullptr) return 0;
        int right=build(root->right,sum);
        sum+=root->val;
        root->val=sum;
        build(root->left,sum);
        return sum;
    }
    TreeNode* convertBST(TreeNode* root) {
        int sum=0;
        build(root,sum);
        return root;
    }
};