#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void dfs(vector<vector<ll>> &adj, vector<ll> &dis, vector<bool> &vis, ll nd,
         vector<vector<bool>> &w, ll &ans) {
  if (adj[nd].size() == 0) {
    vis[nd] = 1;
    ans = max(ans, dis[nd]);
    return;
  }
  vis[nd] = 1;
  for (auto &x : adj[nd]) {
    if (vis[x])
      continue;
    dis[x] = dis[nd] + w[nd][x];
    dfs(adj, dis, vis, x, w, ans);
  }
  return;
}

void solve() {
  ll n;
  cin >> n;
  string s;
  cin >> s;

  vector<vector<ll>> adj(n + 1);
  vector<vector<bool>> w(n + 1, vector<bool>(n + 1, 1));

  for (size_t i = 1; i <= (size_t)n; ++i) {
    char ch = s[i - 1];
    ll l, r;
    cin >> l >> r;
    if (l > 0 && ch == 'L') {
      adj[i].push_back(l);
      w[i][l] = 0;
    }
    if (r > 0 && ch == 'R') {
      adj[i].push_back(r);
      w[i][r] = 0;
    }
  }

  ll ans = 0LL;
  // dfs
  vector<ll> dis(n + 1, 0);
  vector<bool> vis(n + 1, 0);
  dfs(adj, dis, vis, 1, w, ans);
  cout << ans << endl;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
