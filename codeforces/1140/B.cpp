#include <bits/stdc++.h>
#include <cstddef>
#include <cstdlib>
#include <unordered_map>
using namespace std;
using ll = long long;

void solve() {
  ll n;
  cin >> n;
  unordered_map<ll, ll> m;

  for (ll i = 0; i < n; i++) {
    ll x;
    cin >> x;
    m[x] = i;
  }
  ll ans = 0;
  ll curr = 0;
  for (ll i = n; i > 0; i--) {
    ans += abs(curr - m[i]);
    curr = m[i];
  }
  cout << ans << endl;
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
