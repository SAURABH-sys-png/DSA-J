#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> get_factors(ll n) {
  vector<ll> small, large;
  for (ll i = 1; i * i <= n; ++i) {
    if (n % i == 0) {
      small.push_back(i);
      if (i != n / i) {
        large.push_back(n / i);
      }
    }
  }
  reverse(large.begin(), large.end());
  small.insert(small.end(), large.begin(), large.end());
  return small; // Sorted ascending
}

void solve() {
  ll a, b;
  cin >> a >> b;
  if (a == b) {
    cout << -1 << '\n';
    return; // Stop here so nothing else is printed for this test case
  }

  vector<ll> fct1 = get_factors(a);
  vector<ll> fct2 = get_factors(b);

  unordered_set<ll> f1(fct1.begin(), fct1.end());
  unordered_set<ll> f2(fct2.begin(), fct2.end());

  ll ta = LLONG_MAX;
  ll tb = LLONG_MAX;

  // Smallest factor of 'a' that is NOT a factor of 'b'
  for (ll x : fct1) {
    if (f2.count(x) == 0) {
      ta = x;
      break;
    }
  }

  // Smallest factor of 'b' that is NOT a factor of 'a'
  for (ll x : fct2) {
    if (f1.count(x) == 0) {
      tb = x;
      break;
    }
  }

  ll ans = min(ta, tb);
  if (ans == LLONG_MAX) {
    cout << -1 << '\n';
  } else {
    cout << ans << '\n';
  }
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
