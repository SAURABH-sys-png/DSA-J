#include <bits/stdc++.h>
#include <cstddef>
using namespace std;

int main() {
  cin.tie(NULL);
  int n;
  int k;
  cin >> n >> k;
  cout << (n & (k - 1)) << endl;
  return 0;
}
