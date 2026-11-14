#include <bits/stdc++.h>
#include <iostream>
#include <string>
using namespace std;

void auto_sw(char &ch) {
  ch = (ch == 'R') ? 'B' : 'R';
  return;
}

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;

  //
  int ans = 0;
  char curr = 'R';

  for (auto &x : s) {
    if (curr == x) {
      auto_sw(curr);
      continue;
    }
    ans++;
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
