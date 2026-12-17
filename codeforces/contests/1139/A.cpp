#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void solve() {
  int n;
  cin >> n;
  string s;
  cin >> s;
  int cnt = 0;
  char ch = s[0];
  for (auto &x : s) {
    if (x == ch) {
      cnt++;
      continue;
    }
    break;
  }
  cout << cnt << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
