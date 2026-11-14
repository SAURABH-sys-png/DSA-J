#include <bits/stdc++.h>
using namespace std;
#define ll long long
using u32 = unsigned int;
using u64 = unsigned long long;

void solve() {
  int a, b, c;
  cin >> a >> b >> c;
  string ans = (abs(a - b) == abs(b - c) && abs(a - b) == 1) ? "YES" : "NO";
  cout << ans << '\n';
  return;
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
