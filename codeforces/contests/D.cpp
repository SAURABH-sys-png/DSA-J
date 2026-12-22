#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve() {
  ll len, k;
  cin >> len >> k;
  stirng s;
  cin >> s;
  ll idx_w = -1;
  ll cnt_o_l = 0;
  ll idx_l = -1;
  ll cnt_o_w = 0;
  ll cnt = 0;
  for (ll i = 0; i < n; i++) {
    char ch = s[i];
    if (ch == '0')
      cnt++;
    if (ch == 'l') {
      idx_l = max(i, idx_l);
      cnt_o_l = cnt;
    }
    if (ch == 'w') {
      idx_w = max(i, idx_w);
      cnt_o_w = cnt;
    }
  }
}
