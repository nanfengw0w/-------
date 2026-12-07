#include <bits/stdc++.h>
using namespace std;


class Solution {
    int rows,cols;
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
public:
    bool exist(vector<vector<char>>& board, string word) {
        rows = board.size();
        cols = board[0].size();
        for(int i=0;i<rows;i++){
            for(int j=0;j<cols;j++){
                if(board[i][j]==word[0]&&backtrack(board,word,0,i,j))
                    return true;
            }
        }
        return false;
    }
    bool backtrack(vector<vector<char>>& board, string word,int index,int row,int col){
        if(row<0||row>=rows||col<0||col>=cols||board[row][col]!=word[index])
            return false;
        if(index==word.size()-1)
            return true;
        char temp = board[row][col];
        board[row][col] = '#';

        for(int d=0;d<4;d++){
            int nextRow=row+dirs[d][0];
            int nextCol=col+dirs[d][1];
            if(backtrack(board,word,index+1,nextRow,nextCol)){
                board[row][col]=temp;
                return true;
            }
        }
        board[row][col] = temp;
        return false;
    }
};