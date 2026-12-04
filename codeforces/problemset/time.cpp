#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void solve() {
  int h, m;
  cin >> h >> m;
  h = 24 - h;
  h--;
  m = 60 - m;
  cout << (h * 60 + m) << endl;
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
