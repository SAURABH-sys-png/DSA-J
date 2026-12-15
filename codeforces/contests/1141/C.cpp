#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  ll n;
  cin >> n;
  vector<ll> a(n);
  for (auto &x : a)
    cin >> x;

  map<ll, ll> pf;

  int last = -1;
  ll cnt = 0;
  int left = 0;

  for (int i = 0; i < n; i++) {
    if (pf[a[i]] > left) {
      cnt++;
      if (last == a[i]) {
        cnt++;
      }
      last = a[i];
      left = pf[a[i]];
      pf[a[i]] = i + 1;
      continue;
    }
    pf[a[i]] = i + 1;
  }

  cout << cnt << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
