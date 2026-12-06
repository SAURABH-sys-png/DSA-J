#include <bits/stdc++.h>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  vector<int> a(t);
  vector<int> ans;
  for (int i = 0; i < t; i++) {
    cin >> a[i];
    if (i == 0)
      continue;
    if (a[i] > a[i - 1])
      ans.push_back(a[i]);
  }
  cout << ans.size() << '\n';
  for (auto &x : ans)
    cout << x << ' ';
  cout << endl;
  return 0;
}
