#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll is_valid(ll s, ll s_idx, ll sum, map<ll, vector<ll>> &pos) {
  if (s + 1 == 0) {
    // need 0 = sum + 1; then every prefix ending at idx <= s_idx-2 works
    return (sum == -1) ? max(0LL, s_idx - 1) : 0LL;
  }
  ll num = sum - s, den = s + 1;
  if (num % den != 0)
    return 0;
  ll p = num / den;
  auto it = pos.find(p);
  if (it == pos.end())
    return 0;
  auto &v = it->second; // sorted ascending
  return upper_bound(v.begin(), v.end(), s_idx - 2) - v.begin();
}

void solve() {
  ll n;
  cin >> n;
  vector<ll> a(n);
  ll sum = 0;
  for (auto &x : a) {
    cin >> x;
    sum += x;
  }

  map<ll, vector<ll>> pos;
  ll pref = 0;
  for (ll i = 0; i < n - 2; i++) {
    pref += a[i];
    pos[pref].push_back(i);
  }

  ll ans = 0, suf = 0;
  for (ll i = n - 1; i >= 2; i--) {
    suf += a[i];
    ans += is_valid(suf, i, sum, pos);
  }
  cout << ans << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--)
    solve();
}
