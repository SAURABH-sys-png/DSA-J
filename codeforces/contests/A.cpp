#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  string s;
  cin >> s;
  ll ans = 1LL;
  int k = s.size();
  if (s[k - 1] == 'L') {
    cout << -1 << endl;
    return;
  }
  for (ll i = k - 1; i >= 0; i--) {
    char kth = s[i];
    if (kth == 'L')
      ans++;
    else
      ans += (ans + 1);
  }

  cout << ans << endl;
}
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();

  return 0;
}
