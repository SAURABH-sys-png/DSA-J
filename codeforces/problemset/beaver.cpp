#include <bits/stdc++.h>
#include <ostream>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n;
    for (int i = 0; i < n - 1; i++)
      cin >> m;
    cin >> m;
    vector<int> a(m);
    for (auto &x : a)
      cin >> x;
    if (m == 1) {
      cout << 0 << endl;
      continue;
    }
    for (int i = 0; i < m - 1; i++) {
      if (i == 0) {
        cout << m - 1 << ' ' << a[i] << ' ';
        continue;
      }
      cout << a[i] << ' ';
    }
    cout << endl;
  }
  return 0;
}
