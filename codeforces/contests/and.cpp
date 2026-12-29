#include <bits/stdc++.h>
using namespace std;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    vector<int> a(n - 1);
    for (auto &x : a)
      cin >> x;
    // now asn
    vector<int> ans = {a[0]};
    for (int i = 0; i < a.size() - 1; i++)
      ans.push_back(a[i] || a[i + 1]);
    ans.push_back(a[a.size() - 1]);

    for (auto &x : ans)
      cout << x << ' ';
    cout << endl;
  }
  return 0;
}
