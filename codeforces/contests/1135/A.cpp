#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <iostream>
#include <type_traits>
using namespace std;

void solve() {
  int n;
  cin >> n;
  if (n == 1 || n == 2 || n == 3) {
    cout << -1 << endl;
    return;
  }
  if (n & 1) {
    cout << n - 1 << ' ';
    cout << n << ' ';
    n -= 2;
    while (n > 2) {
      cout << n << ' ';
      n--;
    }

    cout << 1 << ' ' << 2 << ' ';
  } else {
    while (n > 2) {
      cout << n << ' ';
      n--;
    }
    cout << 2 << ' ' << 1 << ' ';
  }
  cout << endl;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
