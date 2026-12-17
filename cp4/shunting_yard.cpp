#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  string s;
  cin >> s;
  vector<char> a;
  for (auto &x : s) {
    if ((int)(x - '0') >= 0 && (int)(x - '0') <= 9)
      cout << x << ' ';
    else if (x != ')')
      a.push_back(x);
    else {
      while (true) {
        char tp = *a.end();
        if (tp == '(') {
          a.pop_back();
          break;
        }
        cout << tp << ' ';
        a.pop_back();
      }
    }
  }
  while (!a.empty()) {
    cout << *a.end() << ' ';
    a.pop_back();
  }
  return 0;
}
