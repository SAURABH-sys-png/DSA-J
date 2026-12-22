#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int dfs(vector<int> &adj, vector<bool> &vis, int curr, vector<bool> &is_black,
        vector<int> &ans, int cnt) {
  if (vis[curr])
    return cnt;
  vis[curr] = true;
  ans[curr] = dfs(adj, vis, adj[curr], is_black, ans, cnt + is_black[curr]);
  return ans[curr];
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n + 1, 0);
    for (int i = 1; i <= n; i++) {
      cin >> a[i];
    }
    string s;
    cin >> s;
    vector<bool> is_black(n + 1, false);
    vector<bool> vis(n + 1, false);
    vector<int> ans(n + 1, 0);

    for (int i = 0; i < n; i++) {
      if (s[i] == '0')
        is_black[i + 1] = true;
    }
    for (int i = 1; i <= n; i++) {
      if (!vis[i])
        dfs(a, vis, i, is_black, ans, 0);
    }
    for (int i = 1; i <= n; i++) {
      cout << ans[i] << ' ';
    }
    cout << '\n';
  }
  return 0;
}
