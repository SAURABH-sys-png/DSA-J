#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
  ll n;
  cin >> n;
  ll max_num = 0, min_num = LLONG_MAX;
  for (ll i = 0; i < n; i++) {
      ll x;
      cin >> x;
      max_num = max(max_num, x);
      min_num = min(min_num, x);
  }
  ll ans = max_num | min_num;
  if (min_num < max_num)
      ans = max(ans, min_num | max_num);
  for (int k = 0; k < 62; k++) {
      if (!((max_num >> k) & 1)) continue;
      ll y = (max_num & ~((1LL << (k + 1)) - 1)) | ((1LL << k) - 1);
      if (y >= min_num && y < max_num)
          ans = max(ans, y | max_num);
  }
  cout << ans << '\n';
  return;
}
int main() {
  int t;
  cin >> t;
  while (t--) solve();
  return 0;
}
