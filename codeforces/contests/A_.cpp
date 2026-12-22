#include <bits/stdc++.h>
#include <cstddef>
using namespace std;
using ll = long long;

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  int mx = 0;
  for (auto &x : a) {
    cin >> x;
    mx = max(mx, x);
  }
  cout << ((a[0] == mx || a[n - 1] == mx) ? (mx - 1) : (mx - 2)) << endl;
}

int main() {
  cin.tie(NULL);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
