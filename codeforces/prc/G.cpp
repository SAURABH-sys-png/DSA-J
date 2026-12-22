#include <bits/stdc++.h>
#include <ios>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    int a, b, c, d;
    cin >> a >> b >> c >> d;
    cout << ((a == c || b == d || (abs(a - c) == abs(b - d))) ? "Yes" : "No")
         << endl;
  }
  return 0;
}
