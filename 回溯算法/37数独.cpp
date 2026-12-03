#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        backtrack(board,0);
    }
    bool backtrack(vector<vector<char>>& board,int index){
        if(index==9*9)
            return true;
        int m=9,n=9;//m行，n列
        int i=index/n,j=index%n;
        if(board[i][j]!='.')
            return backtrack(board,index+1);
        for(char ch='1';ch<='9';ch++){
            if(!could(board,i,j,ch))
                continue;
            board[i][j]=ch;
            if(backtrack(board,index+1))
                return true;
            board[i][j]='.';
        }
        return false;
    }
    bool could(vector<vector<char>>& board,int i,int j,char cur){
        for(int k=0;k<9;k++){
            if(board[i][k]==cur) return false;
            if(board[k][j]==cur) return false;
            if(board[(i/3)*3+k/3][(j/3)*3+k%3]==cur) return false; 
        }
        return true;
    }
};











// // 辅助函数：数一下空格 (r, c) 当前还有几个合法数字可填
// int countChoices(int r,int c){
//     int cnt=0,b=(r/3)*3+c/3;
//     for(int d=0;d<9;d++){
//         if(!row[r][d]&&!col[c][d]&&!box[b][d]) cnt++;
//     }
//     return cnt;
// }

// bool backtrack(vector<vector<char>>& board,int idx){
//     if(idx==spaces.size()) return true;

//     // 1. MRV 启发式：从剩余空格里挑候选数最少的换到 idx
//     int best=idx,minCnt=10;
//     for(int k=idx;k<spaces.size();k++){
//         int cnt=countChoices(spaces[k].first,spaces[k].second);
//         if(cnt<minCnt){
//             minCnt=cnt;
//             best=k;
//             if(cnt<=1) break;
//         }
//     }
//     swap(spaces[idx],spaces[best]);

//     // 2. 正常的做选择 -> 递归 -> 撤销选择
//     int i=spaces[idx].first,j=spaces[idx].second;
//     int b=(i/3)*3+j/3;
//     for(int d=0;d<9;d++){
//         if(row[i][d]||col[j][d]||box[b][d]) continue;
//         board[i][j]='1'+d;
//         row[i][d]=col[j][d]=box[b][d]=true;
//         if(backtrack(board,idx+1)) return true;
//         board[i][j]='.';
//         row[i][d]=col[j][d]=box[b][d]=false;
//     }

//     swap(spaces[idx],spaces[best]); // 恢复现场
//     return false;
// }