#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--) {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (auto &x : a)
      cin >> x;
    sort(a.begin(), a.end());
    if (count(a.begin(), a.end(), a.back()) > k) {
      cout << "nO\n";
      continue;
    }
    // b = a[0..n-k) reversed, c = a[n-k..n)
    vector<int> b(a.begin(), a.begin() + (n - k));
    vector<int> c(a.begin() + (n - k), a.end());
    reverse(b.begin(), b.end());
    cout << "yEs\n";
    for (int x : c)
      cout << x << " ";
    for (int x : b)
      cout << x << " ";
    cout << "\n";
  }
  return 0;
}
