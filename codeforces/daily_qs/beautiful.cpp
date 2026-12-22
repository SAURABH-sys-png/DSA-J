#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
using ll = long long;

void solve() {
  ll a, b;
  cin >> a >> b;
  // for no condition find the msb of a and b if msb of b is g8ter than a's then
  // no or -1 else its a yes and seq follows like below then its just a string
  // ops
  unsigned long long msb_a =
      a > 0 ? std::bit_floor(static_cast<unsigned long long>(a)) : 0;
  unsigned long long msb_b =
      b > 0 ? std::bit_floor(static_cast<unsigned long long>(b)) : 0;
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
