#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <type_traits>
using namespace std;
#define ll long long
void solve() {
  ll n, k;
  string s;
  cin >> n >> k >> s;

  ll cnt_1 = 0LL;
  for (auto &x : s) {
    if (x == '1')
      cnt_1++;
  }

  ll cnt_0 = n - cnt_1;

  ll maxi = max(cnt_1, cnt_0);
  ll mini = min(cnt_1, cnt_0);
  ll tmp = maxi + min(k, mini);
  ll tmp_2 = n - tmp;

  cout << (1 + tmp * (tmp + 1) / 2 + tmp_2 * (tmp_2 + 1) / 2) << endl;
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
