#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <ostream>
using namespace std;
#define ll long long

void sovle() {
  ll n, k;
  cin >> n >> k;
  string s;
  cin >> s;
  ll ans = 0;
  if ((ll)s.size() < (2 * k)) {
    cout << -1 << endl;
  } else {
    for (ll i = 0; i < k; i++) {
      if (s[i] == 'L')
        ans++;
    }
    for (ll i = n - 1; i > n - k - 1; i--) {
      if (s[i] == 'R')
        ans++;
    }
    cout << ans << endl;
  }
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    sovle();
  }
  return 0;
}
