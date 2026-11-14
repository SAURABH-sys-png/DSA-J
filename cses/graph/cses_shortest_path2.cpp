#include <bits/stdc++.h>
using namespace std;
#define ll long long

// symmetric hash: {a,b} and {b,a} give the same value
struct PairHash {
    template <class T>
    std::size_t operator () (const std::pair<T, T>& p) const {
        T a = min(p.first, p.second), b = max(p.first, p.second);
        auto h1 = std::hash<T>{}(a);
        auto h2 = std::hash<T>{}(b);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

// symmetric equality: {a,b} counts as the same key as {b,a}
struct PairEq {
    template <class T>
    bool operator () (const std::pair<T, T>& x, const std::pair<T, T>& y) const {
        return (x.first == y.first  && x.second == y.second) ||
               (x.first == y.second && x.second == y.first);
    }
};

vector<ll> dis(int n,int src,vector<vector<pair<int,ll>>>&adj){
  vector<ll> res(n+1,LLONG_MAX);
  vector<char> vis(n+1,0);                 // local, no copy needed
  priority_queue<pair<ll,int>> q;
  res[src] = 0;
  q.push({0,src});

  while(!q.empty()){
    int a = q.top().second;q.pop();
    if(vis[a])continue;
    vis[a]=1;
    for(auto&x:adj[a]){
      int b = x.first; ll w = x.second;
      if(res[a]+w<res[b]){
        res[b] = res[a]+w;
        q.push({-res[b],b});
      }
    }
  }
  return res;
}

void solve(){
  int n,m,q;cin >> n >> m>>q;
  unordered_map<pair<ll,ll>,ll,PairHash,PairEq> mp;
  mp.reserve(m);                           // no rehashing while inserting

  for(int i =0;i<m;i++){
    ll from,to,len;cin >> from>>to>>len;
    auto [it, inserted] = mp.try_emplace({from,to}, len);   // one lookup
    if(!inserted) it->second = min(it->second, len);
  }

  vector<vector<pair<int,ll>>> adj(n+1);
  for(auto& [a_b,w] : mp){
    int a = a_b.first,b = a_b.second;
    adj[a].push_back({b,w});
    adj[b].push_back({a,w});
  }

  unordered_map<int,vector<ll>> all_dist;
  all_dist.reserve(n+1);

  // processing the queries, running dijkstra only when a source is first needed
  string out;
  for(int i = 0;i<q;i++){
    int src,des;cin>>src>>des;
    if(src>des) swap(src,des);             // undirected: dist(a,b) == dist(b,a)
    auto it = all_dist.find(src);
    if(it==all_dist.end()) it = all_dist.emplace(src, dis(n,src,adj)).first;
    ll x = it->second[des];
    if(x==LLONG_MAX) out += "-1\n";
    else { out += to_string(x); out += '\n'; }
  }
  cout << out;
}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  solve();
  return 0;
}
