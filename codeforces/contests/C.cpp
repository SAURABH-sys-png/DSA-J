#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
using ll = long long;

void solve(ll r, vector<ll> &ans, ll n) {
  for (ll i = n - 1; i >= n - r; i--) {
    ans[i]++;
  }

  for (auto &x : ans)
    cout << x << ' ';
  cout << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    ll n, s;
    cin >> n >> s;
    ll sl = (n * (n + 1)) / 2;
    ll sm = (n * (n - 1)) / 2;
    if (sl > s) {
      cout << -1 << endl;
      continue;
    }

    ll st = s - sm;
    ll qt = st / n;
    vector<ll> ans;
    for (ll i = 0; i < n; i++)
      ans.push_back(qt + i);
    solve(st % n, ans, n);
  }
  return 0;
}
