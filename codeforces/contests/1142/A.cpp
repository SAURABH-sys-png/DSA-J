#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  int n;
  ll x;
  cin >> n >> x;

  vector<ll> a(n);
  for (int i = 0; i < n; i++) {
    cin >> a[i];
  }

  ll cur_max_a = LLONG_MIN;
  ll sum_a = 0; // sum of prefix maxes of a[0..i] without x

  ll cur_max_start = x; // prefix max when x is placed at index 0
  ll sum_start = x;     // cost when x is placed at index 0

  for (int i = 0; i < n; i++) {
    // 1. Cost if x is placed at the beginning: [x, a_0, ..., a_i]
    cur_max_start = max(cur_max_start, a[i]);
    sum_start += cur_max_start;

    // 2. Cost if x is placed at the end: [a_0, ..., a_i, x]
    cur_max_a = max(cur_max_a, a[i]);
    sum_a += cur_max_a;
    ll sum_end = sum_a + max(cur_max_a, x);

    cout << max(sum_start, sum_end) << (i + 1 == n ? '\n' : ' ');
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
