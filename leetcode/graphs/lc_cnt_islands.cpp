#include <bits/stdc++.h>
using namespace std;


int dx[4] = {0,1,0,-1};
int dy[4] = {1,0,-1,0};

struct Posi {
  int i,j;
};

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
      size_t rows = grid.size(),cols = grid[0].size();
      vector<vector<bool>> visited(rows,vector<bool> (cols,0));
      map<Posi,vector<Posi>> mp;



      for(size_t r =0;r<rows;r++){
        for(size_t c = 0;c < cols;c++){
          if(grid[r][c] == '0')continue;
          Posi cr;
          cr.i = r;cr.j = c;
          
          for(int i =0;i<4;i++){
            int nr = r + dx[i];int nc = c + dy[i];
            if(nc >= cols || nc < 0 || nr >= rows || nr < 0 || grid[nr][nc] == '0')continue;
            Posi n_posi; n_posi.i = nr;n_posi.j = nc;
            mp[cr].push_back(n_posi);
          }
        }
      }
      /// now i have the adj matrix named mp
      ///
      int ans = 0;
      for(size_t r =0;r<rows;r++){
        for(size_t c = 0;c < cols;c++){
          if(visited[r][c] || grid[r][c] == '0')continue;
          Posi cr;cr.i =r;cr.j = c;
          visited[r][c] = 1;
          ans++;
          queue<Posi> q;
          q.push(cr);
          while(!q.empty()){
            size_t sz = q.size();
            Posi nd = q.front();q.pop();
            for(int i = 0;i<sz;i++){
              q.push(ele);
              int c_r = ele.i;c_c = ele.j;
              visited[c_r][c_c] = 1;
            }
          }
        }
      }


      return ans;
    }
};

int main(){
  return 0;
}
