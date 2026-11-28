#include <bits/stdc++.h>
#include <iostream>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int a, b;
    cin >> a >> b;
    cout << ((b >= (a - 1)) ? 1 : (a)) << '\n';
  }
  return 0;
}
