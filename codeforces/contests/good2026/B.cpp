#include <bits/stdc++.h>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int n, m, x, y;
    cin >> n >> m >> x >> y;
    int prd = n * m;
    if (x == 1 || x == n || y == 1 || y == m) {
      cout << "Alice\n";
      continue;
    } else {
      int tmp = prd - 5;
      if (tmp & 1)
        cout << "Alice\n";
      else
        cout << "Bob\n";
    }
  }
  return 0;
}
