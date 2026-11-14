#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n;
  string s;
  cin >> n >> s;

  int mp[26]; // mp[c] = current representative of letter c
  for (int c = 0; c < 26; c++)
    mp[c] = c;

  long long ans = 0;

  for (int i = 0; i < n / 2; i++) {
    int a = mp[s[i] - 'a'], b = mp[s[n - 1 - i] - 'a'];
    if (a == b)
      continue;
    if (a > b)
      swap(a, b);

    // operations a+1..b; count only those not already done
    // (x not done <=> x is still its own representative)
    for (int x = a + 1; x <= b; x++)
      if (mp[x] == x)
        ans++;

    // merge everything whose rep lies in [a, b] into a
    for (int c = 0; c < 26; c++)
      if (mp[c] >= a && mp[c] <= b)
        mp[c] = a;
  }

  cout << ans << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
