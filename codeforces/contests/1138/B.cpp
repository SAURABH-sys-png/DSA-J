#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
#define ll long long

void solve() {
  ll n, k, p;
  cin >> n >> k >> p;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;

  sort(arr.begin(), arr.end());
  ll sum_tmp = 0LL;
  ll sub_sz = 0;

  ll ans = 0LL;
  for (ll i = 0; i < n; i++) {
    sum_tmp += arr[i];
    sub_sz++;

    if (sum_tmp >= p) {
      ans += sum_tmp;
      sum_tmp = 0;
      sub_sz = 0;
      continue;
    }
    if (sub_sz % k == 0) {
      ans += p;
      sub_sz = 0;
      sum_tmp = 0;
      continue;
    }
  }
  ans += sum_tmp;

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
