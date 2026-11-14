#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n,m,s,t; cin >> n >> m >> s >> t;

  vector<vector<int>> adj(n+1);
  unordered_map<int,int> idx_mini_possible_from_there;

  for(int i=0;i<m;i++){
    int a,b; cin >> a >> b;
    adj[a].push_back(b);

    // fix 1: check the map, not adj[a].size()
    auto it = idx_mini_possible_from_there.find(a);
    if(it == idx_mini_possible_from_there.end())
      idx_mini_possible_from_there[a] = b;
    else
      it->second = min(it->second, b);
  }

  if(s==t){ cout << 0 << '\n'; return; }

  vector<int> dis(n+1, -1);
  deque<int> dq;
  dis[s] = 0;
  dq.push_back(s);

  // fix 2: 0-1 BFS with relaxation
  while(!dq.empty()){
    int nd = dq.front(); dq.pop_front();

    auto it = idx_mini_possible_from_there.find(nd);
    if(it == idx_mini_possible_from_there.end()) continue;
    int mn = it->second;

    for(int x : adj[nd]){
      int w = (x == mn) ? 0 : 1;
      if(dis[x] == -1 || dis[nd] + w < dis[x]){
        dis[x] = dis[nd] + w;
        if(w == 0) dq.push_front(x);
        else dq.push_back(x);
      }
    }
  }

  cout << dis[t] << '\n';
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  solve();
  return 0;
}
