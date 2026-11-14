#include <bits/stdc++.h>
#include <chrono>
#include <iostream>
#include <system_error>
using namespace std;

void sovle() {
  int sz;
  cin >> sz;

  int total = 0;
  cout << "? 1 " << sz << '\n';
  cin >> total;
  if (total == sz || total == 0) {
    cout << "! NO" << '\n';
    return;
  }
  int ft_half = 0;
  cout << "? 1 " << sz / 2 << '\n';
  cin >> ft_half;
  if (ft_half == sz / 2 && ft_half < total) {
    cout << "? " << (sz / 2) + 2 << " " << sz << '\n';
    int hlf = 0;
    cin >> hlf;
    if (hlf == 0) {
      cout << "! NO" << '\n';
      return;
    }
  } else if (ft_half == total && ft_half == sz / 2) {
    cout << "! NO" << '\n';
    return;
  }
  int ftl = 0;
  cout << "? 1 1" << '\n';
  cin >> ftl;

  if (ftl) {
    cout << "! YES" << '\n';
    return;
  }
  if (ftl == 0) {
    cout << "! YES" << '\n';
    return;
  }

  return;

  return;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    sovle();
  }
}
