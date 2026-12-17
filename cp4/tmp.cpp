#include <bits/stdc++.h>
using namespace std;

int main() {
  int n;
  while (cin >> n) {
    int tmp = (n * (n + 1)) / 2;
    while (n--) {
      int x;
      cin >> x;
      tmp -= x;
    }
    cout << ((tmp == 0) ? "Jolly" : "Not jolly") << endl;
  }
  return 0;
}
