#include <bits/stdc++.h>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    if (n & 1) {
      if (((n - 1) / 2) % 2 == 0) {
        cout << 1 << endl;
        continue;
      } else {
        cout << 0 << endl;
        continue;
      }
    } else {
      if ((n / 2) % 2 == 0) {
        cout << 1 << endl;
        continue;
      } else {
        cout << 2 << endl;
        continue;
      }
    }
  }
  return 0;
}
