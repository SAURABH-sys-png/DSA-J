#include <bits/stdc++.h>
#include <climits>
using namespace std;

int main() {
  int n;
  cin >> n;
  int mini = INT_MAX;
  bool flag = 0;
  while (n--) {
    int k;
    cin >> k;
    if (k == 9)
      flag = 1;
    mini = min(k, mini);
  }
  if (flag) {
    cout << mini << endl;
  } else {
    cout << -1 << endl;
  }

  return 0;
}
