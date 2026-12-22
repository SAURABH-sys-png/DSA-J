#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  ll a, b;
  cin >> a >> b;

  if (__lg(b) > __lg(a)) {
    cout << -1 << '\n';
    return;
  }

  ll mask = (1LL << (__lg(a) + 1)) - 1; // use a's MSB for both
  cout << 2 << '\n';
  cout << (a ^ mask) << ' ' << (b ^ mask) << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--)
    solve();
}
