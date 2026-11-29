#include <bits/stdc++.h>
using namespace std;

void solve() {
  int one, two, len;
  cin >> one >> two >> len;
  string s;
  cin >> s;

  int ans = one + two;
  for (auto ch : s) {
    if (ch == '+' && two > 0)
      two++;
    else if (ch == '+' && one > 0) {
      two++;
      one--;
    } else if (ch == '-' && (one > 0) && (two == 1))
      one--;
    else if (ch == '-' && two > 1) {
      two--;
      one++;
    } else if (ch == '-' && two == 0 && one > 0)
      one--;
    else if (ch == '-' && one == 0 && two > 0) {
      one++;
      two--;
    }
    ans = max(ans, one + two);
  }

  cout << ans << endl;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
