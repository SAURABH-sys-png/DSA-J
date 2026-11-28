#include <bits/stdc++.h>
#include <cmath>
#include <iterator>
using namespace std;
#define ll long long

void oslve() {
  ll n;
  cin >> n;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;
  ll lor = 0;

  vector<ll> ans;

  for (ll i = n - 1; i >= 0; i--) {
    if (lor == 1)
      arr[i] = -arr[i];
    if (arr[i] > 0) {
      ans.push_back(i);
      lor ^= 1;
    }
  }

  cout << ans.size() << '\n';
  for (auto &x : ans) {
    cout << x + 1 << ' ';
  }
  cout << '\n';
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    oslve();
  }
  return 0;
}
