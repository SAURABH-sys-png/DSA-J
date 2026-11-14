#include <bit>
#include <bits/stdc++.h>
#include <iostream>
#include <type_traits>
#include <unordered_map>
#include <vector>
using namespace std;
#define ll long long
#define ull unsigned long long

ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
ll freater(ll a, ll b) {
  if (a >= b)
    return a;
  return b;
}

void solve() {
  ll n;
  cin >> n;

  // edge case
  if (n == 0) {
    cout << 0 << '\n';
    return;
  }

  ll Xor = 0LL;
  vector<ll> arr(n, 0);

  // iterate from the last value down to 1
  for (ll i = n; i >= 1; i--) {
    ll cur = Xor ^ i;
    ll tw_cur = Xor ^ (2 * i);

    if (cur >= tw_cur)
      Xor = cur;
    else {
      arr[i - 1] = 1;
      Xor = tw_cur;
    }
  }

  for (auto &x : arr)
    cout << x << ' ';
  cout << '\n';
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
