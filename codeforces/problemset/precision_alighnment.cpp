#include <bits/stdc++.h>
#include <ios>
using namespace std;
#define ll long long

void solve() {
  ll n, k;
  cin >> n >> k;
  vector<vector<ll>> arr(n);

  for (auto &row : arr) {
    ll a, b, c;
    cin >> a >> b >> c;
    row = {a, b, c};
  }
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
