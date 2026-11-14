#include <bits/stdc++.h>
#include <climits>
using namespace std;
#define ll long long
using u32 = unsigned int;
using u64 = unsigned long long;
#define vi vector<int>

void solve() {
  int n;
  cin >> n;
  int smlest_tilll_nw = INT_MAX;
  int ans = 0;
  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    if (x < smlest_tilll_nw) {
      ans += x;
      smlest_tilll_nw = x;
    } else {
      ans += smlest_tilll_nw;
    }
  }

  cout << ans << '\n';
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
