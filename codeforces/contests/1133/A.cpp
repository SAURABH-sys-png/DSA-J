#include <bits/stdc++.h>
#include <ios>
#include <optional>
#include <system_error>
#include <vector>
using namespace std;
#define ll long long
using u32 = unsigned int;

bool isPowerOfTwo(ll &n) {
  // A power of 2 must be greater than 0
  return n > 0 && (n & (n - 1)) == 0;
}
// main sol
void solve() {
  int n, k;
  cin >> n >> k;
  int cnt_a_even = 0, cnt_b_even = 0, cnt_a_odd = 0, cnt_b_odd = 0;

  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    if (x & 1)
      cnt_a_odd++;
    else
      cnt_a_even++;
  }

  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    if (x & 1)
      cnt_b_odd++;
    else
      cnt_a_even++;
  }

  if (k % 2 == 0) {
    if (cnt_b_odd <= cnt_a_odd) {
      cout << "YES" << '\n';
      return;
    } else {
      cout << "NO" << '\n';
      return;
    }
  } else {
    if (cnt_a_odd <= cnt_b_odd) {
      cout << "YES" << '\n';
      return;
    } else {
      cout << "NO" << '\n';
      return;
    }
  }

  return;
}

int main() {
  cin.tie(nullptr);
  std::ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
