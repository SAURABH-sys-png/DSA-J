#include <bits/stdc++.h>
using namespace std;

// step one is to initialise the shortest distance as infinitu  to all other nodes
// step two is to initialise a priority queue

#define ll long long 
struct PairHash {
    template <class T1, class T2>
    std::size_t operator () (const std::pair<T1, T2>& p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);
        
        // Combine the two hashes (using a bit shift to avoid collisions)
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};
void solve(){
  ll n,m;cin >> n>>m;
  vector<vector<pair<ll,ll>>> adj(n+1);
  unordered_map<pair<ll,ll>,ll,PairHash> mp;


  for(ll i =0;i<m;i++){
    ll from,to,len;cin >> from >> to >> len;
    if(mp.find({from,to})!=mp.end()){mp[{from,to}]=min(mp[{from,to}],len);continue;}
    mp[{from,to}] = len;
  }

  for(auto& [pr,weig] : mp){
    ll a = pr.first,b = pr.second,w = weig;
    adj[a].push_back({b,w});
  }

  vector<bool> vis(n+1,0);
  vector<ll> dis(n+1,LLONG_MAX);
  dis[1] = 0;
  priority_queue<pair<ll,ll>> q;

  q.push({0,1});

  while(!q.empty()){
    ll a = q.top().second;q.pop();
    if(vis[a])continue;
    vis[a]=1;
    for(auto&u:adj[a]){
      ll b = u.first,w = u.second;
      if(dis[a]+w < dis[b]){
        dis[b] = dis[a] +w;
        q.push({-dis[b],b});
      }
    }
  }

  for(ll i = 1;i<=n;i++){
    cout << dis[i] << ' ';
  }

  return;

}

int main(){
  solve();
  return 0;
}
