#include <bits/stdc++.h>
#include <cmath>
using namespace std;
#define ll long long

void oslve() {
  ll n;
  cin >> n;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;
  ll ans = 0;
  vector<ll> res_vec;
  for (ll i = 0; i < n; i++) {
    if (i == 0) {
      ans++;
      res_vec.push_back(1);
    }
    if (arr[i] > 0 && i > 0) {
      ans += 2;
      res_vec.push_back(i + 1);
      res_vec.push_back(i);
    }

    cout << ans << '\n';
    for (auto &x : res_vec) {
      cout << x << ' ';
    }

    cout << endl;
  }
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    oslve();
  }
  return 0;
}
