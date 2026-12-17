#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int n;
  cin >> n;
  set<int> s;
  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    s.insert(x + i);
  }
  cout << s.size() << endl;
  return 0;
}
