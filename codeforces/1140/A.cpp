#include <bits/stdc++.h>
#include <climits>
#include <ios>
using namespace std;
using ll = long long;

set<int> s = {1, 3, 4, 6, 7, 9, 10, 12, 13, 15};
void solve() {

  int n;
  cin >> n;
  vector<int> a(n);
  for (auto &x : a)
    cin >> x;

  int mini = INT_MAX;
  for (auto &x : a) {
    if (s.count(x))
      mini = min(mini, x);
  }

  if (mini == INT_MAX) {
    cout << -1 << endl;
    return;
  }

  cout << mini << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
