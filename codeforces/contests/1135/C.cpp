#include <bits/stdc++.h>
#include <cmath>
#include <cstddef>
#include <ios>
#include <type_traits>
using namespace std;
#define ll long long

const long long MOD = 1e9 + 7;

long long power(long long b, long long e) {
  long long r = 1;
  b %= MOD;
  while (e) {
    if (e & 1)
      r = r * b % MOD;
    b = b * b % MOD;
    e >>= 1;
  }
  return r;
}

void solve() {
  int n;
  cin >> n;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;

  sort(arr.begin(), arr.end());
  ll ans = 1;
  for (int i = 0; i < n; i++) {
    bool flag = (i == 0 || arr[i] != arr[i - 1]) &&
                (i + 1 == n || arr[i] != arr[i + 1]);
    if (!flag)
      break;
    ans = (ans + pow(arr[i] - 1, i + 1)) % MOD;
  }
  cout << ans << '\n';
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
