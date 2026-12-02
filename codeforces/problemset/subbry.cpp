#include <bits/stdc++.h>
#include <ios>
#include <iostream>
using namespace std;
#define ll long long

void solve() {
  ll n;
  cin >> n;
  vector<ll> a(n), b(n);
  for (auto &x : a)
    cin >> x;
  for (auto &x : b)
    cin >> x;

  ll val = 0LL;
  for (ll i = n - 1; i >= 0; --i) {
    ll del = a[i] - b[i];
    val = max(del + val, -val);
  }

  cout << ((val > 0) ? "Sunny" : (val == 0) ? "Draw" : "Aubrey") << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();
}
