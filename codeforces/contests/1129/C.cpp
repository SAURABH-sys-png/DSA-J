#include <bits/stdc++.h>
using namespace std;

#define ll long long

vector<int> shortestPath(int n, vector<vector<int>>& edges, int start, int end) {
    vector<vector<int>> adj(n + 1);
    for (auto& e : edges) {
        adj[e[0]].push_back(e[1]);
        adj[e[1]].push_back(e[0]);   // undirected
    }

    vector<int> dist(n + 1, -1), parent(n + 1, -1);
    queue<int> q;
    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == end) break;                 // shortest path already found
        for (int v : adj[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    if (dist[end] == -1) return {};          // unreachable

    vector<int> path;
    for (int v = end; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}
void solve(){
  int n,m;cin >> n >> m;
  vector<vector<int>> edges;

  // so store the indices using the hashtable for later accesing 
  unordered_map<pair<int,int>,int> pr_idx;
  for(int idx = 0;idx<n-1;idx++){
    int parent,child;cin >> parent>>child;
    edges.push_back({parent,child});
  }
  vector<int> ops(m);
  for(auto&x:ops){
    cin >> x;
  }
  
  for(auto&x :ops){
    edges.push_back({1,x});


    vector<int> sh = shortestPath((int)edges.size(),edges,1,n);
    if(sh.size()){
      int ft_nd = sh[0];
      edges[pr_idx[{1,ft_nd}]] = {1,1};
      vector<int> sec_sh = shortestPath((int)edges.size(),edges,1,n);
      if(sh.size())continue;
      edges[pr_idx[{1,1}]] = {1,ft_nd};
    }
  }
  vector<int> ans = shortestPath((int)edges.size(),edges,1,n);
  cout << (int)ans.size() <<'\n';


  }
}

int main(){

  int t;cin >> t;
  while(t--)solve();
  return 0;
}
