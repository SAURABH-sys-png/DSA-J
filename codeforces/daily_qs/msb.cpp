#include <bits/stdc++.h>
#include <cstdint>
using namespace std;

int getPo(uint32_t &x) {
  if (x == 0)
    return -1;
  return 31 - __builtin_clz(x);
}
uint32_t getV(uint32_t &x) {
  if (x == 0)
    return 0;
  return (1U << (31 - __builtin_clz(x)));
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    uint32_t x;
    cin >> x;
    cout << getV(x) - 1 << endl;
  }
}
