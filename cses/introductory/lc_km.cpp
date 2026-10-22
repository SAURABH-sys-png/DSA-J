#include <bits/stdc++.h>
using namespace std;

using u32 = unsigned int;

int dx[8] = {1,-1,1,-1,2,2,-2,-2};
int dy[8] = {2,2,-2,-2,1,-1,1,-1};

vector<pair<int,int>> next_moves(const vector<vector<bool>>& visited, pair<int,int> pr){
  auto [ci, cj] = pr;
  int sz = (int)visited.size();
  vector<pair<int,int>> res;
  for(int k = 0; k < 8; k++){
    int ni = ci + dx[k];
    int nj = cj + dy[k];
    if(ni >= sz || ni < 0 || nj >= sz || nj < 0 || visited[ni][nj]) continue;
    res.push_back({ni, nj});
  }
  return res;
}

int main(){
  int n; cin >> n;
  vector<vector<bool>> visited(n, vector<bool>(n, false));
  vector<vector<int>> ans(n, vector<int>(n, -1));

  queue<pair<int,int>> q;
  q.push({0,0});
  visited[0][0] = true;

  int depth = 0;
  while(!q.empty()){
    size_t sz = q.size();
    for(size_t idx = 0; idx < sz; idx++){
      auto tp = q.front(); q.pop();
      auto [ci, cj] = tp;
      ans[ci][cj] = depth;
      for(auto &[ni, nj] : next_moves(visited, tp)){
        visited[ni][nj] = true;
        q.push({ni, nj});
      }
    }
    depth++;
  }

  for(auto &row : ans){
    for(auto &x : row) cout << x << ' ';
    cout << '\n';
  }
}
