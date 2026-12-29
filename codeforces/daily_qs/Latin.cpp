#include <bits/stdc++.h>
using namespace std;

int main() {
  int t;
  cin >> t;
  while (t--) {
    int itr = 3;
    bool a = 0, b = 0, c = 0;
    while (itr--) {
      string tmp;
      cin >> tmp;
      if (tmp[0] == '?' || tmp[1] == '?' || tmp[2] == '?') {
        if (tmp[0] == 'A' || tmp[1] == 'A' || tmp[2] == 'A')
          a = 1;
        if (tmp[0] == 'B' || tmp[1] == 'B' || tmp[2] == 'B')
          b = 1;
        if (tmp[0] == 'C' || tmp[1] == 'C' || tmp[2] == 'C')
          c = 1;

        cout << (((a & b) ? 'C' : ((a & c) ? 'B' : 'A'))) << endl;
        a = 0;
        b = 0;
        c = 0;
      }
    }
  }
}
