#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
using ll = long long;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n);
    int lg = 0;
    for (int i = 0; i < n; i++) {
      cin >> a[i];
      lg = max(lg, a[i]);
    }

    bool bad = false;
    for (int i = 0; i + 1 < n; i++) {
      if (abs(a[i] - a[i + 1]) > 1) {
        bad = true;
        break;
      }
    }
    if (bad) {
      cout << -1 << endl;
      continue;
    }

    vector<vector<int>> adj(lg + 1);
    int ans = 0;
    vector<bool> vis(n, false);
    for (int i = 0; i < n; i++)
      adj[a[i]].push_back(i);
    ///////////////////////////////////
    for (int v = 0; v <= lg; v++) {
      for (int i : adj[v]) {
        if (vis[i])
          continue;
        vis[i] = true;
        int tmp = a[i] + 1;
        ans++;
        while (tmp <= lg) {
          for (int j : adj[tmp])
            if (a[i] + abs(j - i) == a[j])
              vis[j] = true;
          tmp++;
        }
      }
    }
    cout << ans << endl;
  }
}
