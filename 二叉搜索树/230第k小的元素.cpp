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
//     int kthSmallest(TreeNode* root, int k) {
//         return inordered(root,k)->val;
//     }
//     TreeNode* inordered(TreeNode* cur,int &k){
//         if(cur==nullptr)
//             return nullptr;
//         TreeNode* left=inordered(cur->left,k);
//         if(left!=nullptr)    return left;
//         k--;
//         if(k==0)
//             return cur;
//         return inordered(cur->right,k);
//     }
// };

//上文是中序遍历的递归思路

class Solution {
public:
    int kthSmallest(TreeNode* root, int k) {
        stack<TreeNode*> st;
        while(root||!st.empty()){
            while(root){
                st.push(root);
                root=root->left;
            }
            root =st.top();
            st.pop();
            k--;
            if(k==0) return root->val;
            root=root->right;
        }
        return -1;
    }
};