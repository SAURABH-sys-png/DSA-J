#include <algorithm>
#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
#define ll long long
void solve() {
  ll n, k;
  cin >> n >> k;
  if (k & 1) {
    ll mini = (((k - 1) / 2) * 3) + 1;
    ll maxi = (((k - 1) / 2) * 5) + 3;
    if (n >= mini && n <= maxi)
      cout << "YES\n";
    else
      cout << "NO\n";
    return;
  } else {
    ll mini = (k / 2) * 3;
    ll maxi = (k / 2) * 5;
    if (n >= mini && n <= maxi)
      cout << "YES\n";
    else
      cout << "NO\n";
    return;
  }
  return;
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
