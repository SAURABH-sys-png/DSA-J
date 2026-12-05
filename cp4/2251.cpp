#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <unordered_map>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  // postfix calculator
  vector<char> stk;
  string s;
  printf("Pls enter the string :");
  cin >> s;
  for (auto &x : s) {
    if ((int)(x - '0') >= 0 && (int)(x - '0') <= 9)
      stk.push_back(x);
    else if (x == '/') {
      char tp = *stk.end();
      stk.pop_back();
      char tp2 = *stk.end();
      stk.pop_back();
      int tp_i = tp - '0';
      int tp2_i = tp2 - '0';
      stk.push_back((char)(tp2_i / tp_i));
    } else if (x == '*') {
      // same thing pull the top two elements and then multiply them and push
      // them back
      //
    }
  }
  return 0;
}
