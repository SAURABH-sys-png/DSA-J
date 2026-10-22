#include <bits/stdc++.h>
using namespace std;




int dx = {-1,0,1,0};
int dy = {0,-1,0,-1};
class Solution {
public:
    void dfs(vector<vector<char>>&board,vector<vector<bool>>&visited){
      size_t n_rows = board.size(),n_cols = board[0].size();
      map<pair<int,int>,vector<pair<int,int>>> mp;
      for(size_t r = 0;r<n_rows;r++){
        for(size_t c =0;c < n_cols;c++){
          if(board[r][c] == 'O'){
            pair<int,int> tmp = {r,c};

            for(int idx = 0;idx < 4;idx++){
              size_t nr = r + dx[i];size_t nc =c + dy[i];
              if(nr >= n_rows || nr < 0 || nc >= n_cols || nc < 0 || board[nr][nc] == 'X')continue;
              mp[tmp].push_back({nr,nc});
            }
          }
        }
      }
      

      
      for(size_t r = 0;r<n_rows ; r++){
        // rows changing and cols const ie 0
        if(visited[r][0] || board[r][0] == 'X')continue;
        
        visited[r][0] = 1;
        queue<pair<int,int>> q;
        q.push({r,0});

        while(!q.empty()){
          size_t sz = q.size();
          for(size_t idx = 0;idx<sz;idx++){
            pair<int,int> nd = q.front();q.pop();
            visited[nd.i][nd.j] = 1;
            for(auto& ele : mp[nd]){
              if(visited[ele.i][ele.j] || board[r][0] == 'X')continue;
              q.push(ele);
            }
          }
        }
      }


        for(size_t r = 0;r<n_rows ; r++){
        // rows changing and cols const ie 0
        if(visited[r][n_cols-1] || board[r][n_cols-1] == 'X')continue;
        
        visited[r][n_cols-1] = 1;
        queue<pair<int,int>> q;
        q.push({r,n_cols-1});

        while(!q.empty()){
          size_t sz = q.size();
          for(size_t idx = 0;idx<sz;idx++){
            pair<int,int> nd = q.front();q.pop();
            visited[nd.i][nd.j] = 1;
            for(auto& ele : mp[nd]){
              if(visited[ele.i][ele.j] || board[r][0] == 'X')continue;
              q.push(ele);
            }
          }
        }
      }


              for(size_t c = 0;c<n_cols ; c++){
        // rows changing and cols const ie 0
        if(visited[0][c] || board[0][c] == 'X')continue;
        
        visited[0][c] = 1;
        queue<pair<int,int>> q;
        q.push({0,c});

        while(!q.empty()){
          size_t sz = q.size();
          for(size_t idx = 0;idx<sz;idx++){
            pair<int,int> nd = q.front();q.pop();
            visited[nd.i][nd.j] = 1;
            for(auto& ele : mp[nd]){
              if(visited[ele.i][ele.j] || board[r][0] == 'X')continue;
              q.push(ele);
            }
          }
        }
      }


            for(size_t c = 0;r<n_cols ; c++){
        // rows changing and cols const ie 0
        if(visited[n_rows-1][c] || board[n_rows-1][c] == 'X')continue;
        
        visited[n_rows-1][c] = 1;
        queue<pair<int,int>> q;
        q.push({n_rows-1,c});

        while(!q.empty()){
          size_t sz = q.size();
          for(size_t idx = 0;idx<sz;idx++){
            pair<int,int> nd = q.front();q.pop();
            visited[nd.i][nd.j] = 1;
            for(auto& ele : mp[nd]){
              if(visited[ele.i][ele.j] || board[r][0] == 'X')continue;
              q.push(ele);
            }
          }
        }
      }





      for(size_t r = 0;r < n_rows;r++){
        for(size_t c =0;c < n_cols;c++){
          if(visited[r][c])continue;
          board[r][c] = 'X';
        }
      }

      return;
    }
    void solve(vector<vector<char>>& board) {
        vector<vector<bool>> visited(board.size(),vector<bool> (board[0].size(),0));
        dfs(board,visited);
        return;
    }
};

int main(){
  return 0;
}
