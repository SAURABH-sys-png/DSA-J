#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll count_leafs(vector<vector<ll>> &a, ll nd, vector<bool> &vis,
               vector<ll> &lfs) {
  if (a[nd].size() == 1 && vis[a[nd][0]]) {
    vis[nd] = true;
    lfs[nd] = 1;
    return 1;
  }
  vis[nd] = true;
  for (auto &x : a[nd]) {
    if (vis[x])
      continue;
    lfs[nd] += count_leafs(a, x, vis, lfs);
  }
  return lfs[nd];
}

void solve() {
  ll ne;
  cin >> ne;
  vector<vector<ll>> adj(ne + 1);
  vector<bool> vis(ne + 1, 0);
  for (ll i = 0; i < ne - 1; ++i) {
    ll a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  };
  vector<ll> lfs(ne + 1, 0);
  ll tp = count_leafs(adj, 1, vis, lfs);
  ll as;
  vector<ll> ans;
  cin >> as;
  for (ll i = 0; i < as; i++) {
    ll a, b;
    cin >> a >> b;
    ll tmp = lfs[a] * lfs[b];
    ans.push_back(tmp);
  }

  for (auto &x : ans)
    cout << x << '\n';
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
