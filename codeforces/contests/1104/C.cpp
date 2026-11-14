#include <bits/stdc++.h>
using namespace std;
#define ll long long

void solve() {
  int n;
  cin >> n;
  vector<ll> arr(n);
  for (auto &x : arr)
    cin >> x;
  ll maxi = 0LL;
  for (int i = 0; i < n - 1; i++) {
    if (arr[i] > arr[i + 1]) {
      maxi = arr[i] + arr[i + 1];
      arr[i + 1] = maxi;
    }
  }

  cout << arr[n - 1] << '\n';
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
