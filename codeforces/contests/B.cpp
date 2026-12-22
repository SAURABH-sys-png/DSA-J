#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  ll n, s;
  cin >> n >> s;

  vector<ll> ans;
  if (n & 1) {
    ll tmp = s / n;
    ll k = (n - 1) / 2;
    ll st = tmp - k;
    for (ll i = 0; i < n; i++) {
      ans.push_back(st + i);
    }
  } else {
    ll mid = s / n;
    for (ll i = 1; i <= (n / 2); i++) {
      ans.push_back(mid + i);
      ans.push_back(mid - i);
    }
  }
  for (auto &x : ans)
    cout << x << ' ';
  cout << endl;
  return;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }

  return 0;
}
