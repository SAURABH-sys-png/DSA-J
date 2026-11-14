#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
  ll n, l, r;
  cin >> n >> l >> r;
  vector<ll> arr(n);
  for (auto &x : arr) {
    cin >> x;
  }

  vector<ll> dp(n + 1, 0);

  for (ll idx = 1; idx <= n; idx++) {
    dp[idx] = dp[idx - 1] + arr[idx - 1];
  }

  ll p1 = 0;
  ll p2 = 1;
  ll ans = 0;
  ll sum = 0LL;
  while (p1 <= n && p2 <= n) {
    sum = dp[p2] - dp[p1];
    if (sum <= r && sum >= l)
      ans++;
    if (p2 <= p1) {
      p2++;
      continue;
    }
    if (sum < l) {
      p2++;
    } else if (sum > r) {
      p1++;
    } else {
      p2++;
    }
  }

  cout << ans << endl;
  return 0;
}
