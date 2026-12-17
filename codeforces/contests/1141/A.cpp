#include <bits/stdc++.h>
using namespace std;

void solve() {
  int k;
  string s;
  cin >> k >> s;
  int ans = 0;
  char ch = s[0];
  bool flag = false;
  for (int i = 1; i <= k; i++) {
    if (s[i] == ch && !flag) {
      ans++;
      flag = 1;
    } else if (s[i] != ch) {
      ch = s[i];
      flag = 0;
    }
  }

  cout << ans << endl;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
