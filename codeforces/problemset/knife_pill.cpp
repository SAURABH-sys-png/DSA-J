#include <bits/stdc++.h>
#include <climits>
#include <cstddef>
#include <ios>
#include <queue>
#include <tuple>
using namespace std;
#define ll long long

ll gt(ll a, ll b) {
  ll ans = (a > b) ? a : b;
  return ans;
}
void solve() {
  ll n, m;
  cin >> n >> m;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;

  priority_queue<ll> pq;
  ll sum = 0LL, ans = LLONG_MIN;

  for (ll i = 0; i < n; i++) {
    if ((ll)pq.size() == m - 1)
      ans = gt(ans, m * arr[i] - sum);
    sum += arr[i];
    pq.push(arr[i]);

    if ((ll)pq.size() == m) {
      sum -= pq.top();
      pq.pop();
    }
  }

  cout << ans << '\n';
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
