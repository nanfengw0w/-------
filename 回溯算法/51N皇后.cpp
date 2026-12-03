#include <bits/stdc++.h>
using namespace std;

class Solution {
    vector<vector<string>> res;
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n,string(n,'.'));
        backtrack(board,0);
        return res;
    }
    void backtrack(vector<string>& board,int row){
        if(row==board.size()){
            res.push_back(board);
            return;
        }
        for(int col=0;col<board.size();col++){
            if(could(board,row,col)){
                board[row][col]='Q';
                backtrack(board,row+1);
                board[row][col]='.';
            }
        }
    }
    bool could(vector<string>& board,int row,int col){
        int n=board.size();
        for(int i=0;i<row;i++){
            if(board[i][col]!='.')
                return false;
        }
        for(int k=1;row-k>=0&&col-k>=0;k++){
            if(board[row-k][col-k]!='.')
                return false;
        }
        for(int k=1;row-k>=0&&col+k<n;k++){
            if(board[row-k][col+k]!='.')
                return false;
        }
        return true;
    }
};