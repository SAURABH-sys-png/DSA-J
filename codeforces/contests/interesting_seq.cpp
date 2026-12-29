#include <bits/stdc++.h>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;
    if (n > m) {
      cout << "NO\n";
      continue;
    }
    cout << "YES\n";
    if (n & 1 || (n % 2 == 0 && m & 1)) {
      for (int i = 0; i < n - 1; i++) {
        cout << 1 << ' ';
      }
      cout << m - n + 1 << '\n';

    } else {
      for (int i = 0; i < n - 2; i++) {
        cout << 1 << ' ';
      }
      cout << (m - n) / 2 << ' ' << (m - n) / 2 << endl;
    }
  }
  return 0;
}
