#include <bits/stdc++.h>
using namespace std;

int main() {
  unsigned int n;
  cin >> n;
  int k = __builtin_ctz(n);
  cout << (n & ~(1 << k)) << endl;
  return 0;
}
