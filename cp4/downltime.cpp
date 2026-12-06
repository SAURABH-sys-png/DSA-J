#include <bits/stdc++.h>
#include <cmath>
using namespace std;
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int n, k;
  cin >> n >> k;
  vector<int> a(n);
  for (auto &x : a)
    cin >> x;

  int mx = 0, l = 0;
  for (int r = 0; r < n; r++) {
    while (a[r] - a[l] >= 1000)
      l++;
    mx = max(mx, r - l + 1);
  }
  cout << (mx + k - 1) / k << endl;
  return 0;
}
