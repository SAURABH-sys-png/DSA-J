#include <bits/stdc++.h>
#include <ostream>
#include <unordered_map>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> ar(n);
  for (auto &x : ar) {
    cin >> x;
  }
  if (n <= 2) {
    cout << n << '\n';
    for (auto &x : ar)
      cout << x << '\n';
    return;
  }

  sort(ar.begin(), ar.end());

  vector<bool> vis(n, 0);
  vector<int> ans;
  for (int i = 0; i < n - 1; i++) {
    if (ar[i] < ar[i + 1]) {
      vis[i] = 1;
      ans.push_back(ar[i]);
    }
  }

  for (int i = n - 1; i >= 0; i--) {
    if (vis[i])
      continue;
    ans.push_back(ar[i]);
  }
  int cnt = 0;
  for (int i = 0; i < n - 1; i++) {
    if (ans[i] == ans[i + 1])
      continue;
    cnt++;
  }
  if (ar[n - 1] == ar[n - 2])
    cnt++;
  cout << cnt + 1 << '\n';
  for (auto &x : ans)
    cout << x << ' ';
  cout << endl;
  return;
}

int main() {

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
