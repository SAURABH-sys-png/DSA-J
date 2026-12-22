// Live stream (proof): https://www.youtube.com/watch?v=_rokL5Rmsn4
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define vi vector<int>
#define vii vector<vector<int>>

// printintg functions
void pv(vector<int> &v) {
  for (auto &x : v)
    cout << x << ' ';
  cout << endl;
}
// ll compari
ll gt(ll a, ll b) { return ((a > b) ? a : b); }
ll sm(ll a, ll b) { return ((a > b) ? b : a); }

// solve

// produce depths
void dpt(vii &adj, vii &depths, int root, int n, vi &dis, vi &parity) {
  vector<bool> vis(n + 1, false);
  dis[root] = 1;
  queue<int> q;
  vis[root] = 1;
  depths[1].push_back(root);
  q.push(root);
  while (!q.empty()) {
    int tp = q.front();
    q.pop();
    for (auto &x : adj[tp]) {
      if (vis[x])
        continue;
      vis[x] = 1;
      parity[x] = tp;
      dis[x] = dis[tp] + 1;
      depths[dis[x]].push_back(x);
      q.push(x);
    }
  }
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  // input
  int n, k, r;
  cin >> n >> k >> r;
  vii adj(n + 1);
  for (int i = 0; i < n - 1; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  vi dis(n + 1, 0), parity(n + 1, 0);
  vii depths(n + 1);
  dpt(adj, depths, r, n, dis, parity);

  vector<ll> sz(n + 1, 1);
  for (ll i = n; i >= 2; i--) {
    for (auto &x : depths[i])
      sz[parity[x]] += sz[x];
  }

  vector<ll> val;
  for (int i = 1; i <= n; i++) {
    val.push_back((dis[i] - sz[i]));
  }

  sort(val.rbegin(), val.rend());
  ll ans = 0LL;
  for (int i = 0; i < k; i++) {
    ans += val[i];
  }

  cout << ans << endl;

  // dfs
  return 0;
}
