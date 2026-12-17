#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
using ll = long long;
void solve() {
  ll n;
  cin >> n;
  string s;
  cin >> s;
  int nums = 1;
  ll ans = 0LL;
  for (ll i = 1; i < n; i++) {
    if ((s[i] == 'R' && s[i - 1] == 'L') || (s[i] == 'L' && s[i] == 'R')) {
      nums++;
      ans += nums;
    } else if (s[i] == 'D' && s[i - 1] == 'U' ||
               s[i] == 'U' && s[i - 1] == 'D') {
      nums++;
      ans += nums;
    } else if (s[i] == s[i - 1])
      nums++;
    else
      nums = 1;
  }
  cout << ans << endl;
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
