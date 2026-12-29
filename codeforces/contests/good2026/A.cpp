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
    vector<int> a(n);
    for (auto &x : a)
      cin >> x;

    sort(a.begin(), a.end());
    set<int> s;
    for (int i = 0; i < n; i++) {
      for (int j = i; j < n; j++) {
        s.insert(a[i] + a[j]);
      }
    }
    int ans = 0;
    for (int i = n - 1; i >= 0; i--) {
      if (s.count(a[i]))
        ans++;
    }

    cout << ans << endl;
  }
}
