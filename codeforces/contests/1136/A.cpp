#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void solve() {
  int sum;
  cin >> sum;

  int x = 0;
  int ans = INT_MAX;

  for (int i = 1; i <= sum; i++) {
    int num = ((sum * 2) - (3 * i) + (i * i));
    // if ((double)x / (2 * i) > x / (2 * i)) {
    int den = 2 * i;

    x = (num + den - 1) / den;
    // x++;
    ans = min(ans, i + x);
    //}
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
