#include <bits/stdc++.h>
#include <vector>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  bool has = 0;
  int i = 0;
  for (auto &x : a) {
    cin >> x;
    if (i > 0 && i < n - 1 && x > 1)
      has = 1;
    i++;
  }

  if (has) {
    int sum = 0;
    for (auto &x : a)
      sum += x;
    cout << sum - 1 << '\n';
  } else if (n >= 2 && (a[0] > 1 || a[n - 1] > 1)) {
    int sum = a[0] + a[n - 1] - 1;
    cout << sum << '\n';
  } else if (n == 1) {
    cout << a[0] << '\n';
  } else
    cout << -1 << '\n';

  return;
}
int main() {
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
