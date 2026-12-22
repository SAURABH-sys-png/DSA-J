#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;
using ll = long long;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int n;
  cin >> n;
  ll xorA = 0, xorB = 0;
  vector<ll> a(n);
  for (auto &x : a)
    cin >> x;
  sort(a.rbegin(), a.rend());
  for (ll i = 0; i < n; i++) {
    ll tmp1 = xorA ^ a[i];
    ll tmp2 = xorB ^ a[i];
    if (tmp1 > tmp2 && tmp1 >= (xorA + a[i]))
      xorA = tmp1;
    else
      xorB = tmp2;
  }
  cout << (xorA + xorB) << endl;
  return 0;
}
