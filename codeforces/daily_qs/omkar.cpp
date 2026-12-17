#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  ll n, m;
  cin >> n >> m;
  vector<bool> a(n + 1, 0);
  while (m--) {
    ll x, y, z;
    cin >> x >> y >> z;
    a[y] = 1;
  }

  ll ct = 1;
  for (ll i = 1; i <= n; i++) {
    if (!a[i]) {
      ct = i;
      break;
    }
  }

  for (ll i = 1; i <= n; i++) {
    if (i == ct)
      continue;
    cout << ct << ' ' << i << '\n';
  }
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
