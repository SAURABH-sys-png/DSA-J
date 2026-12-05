#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);

  for (auto &x : a)
    cin >> x;
  sort(a.rbegin(), a.rend());
  vector<int> o(n);
  int tmp = a[n - 1];
  for (int i = n - 1; i >= 0; i--) {
    tmp = tmp | a[i];
    o[i] = tmp;
  }
  int ans = 0;
  int cur_or = a[0];
  for (int i = 0; i < n - 1; i++) {
    int nxt_or = o[i + 1];
    cur_or = cur_or | a[i];

    if (cur_or - nxt_or >= 0)
      ans++;
  }

  cout << ans << endl;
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
