#include <bits/stdc++.h>
#include <ios>
using namespace std;
using ll = long long;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    int n;
    cin >> n;
    string s;
    cin >> s;
    int ans = 0;
    vector<bool> vis(n, false);
    if (s[0] == 'B') {
      ans++;
      vis[0] = 1;
    }
    for (int i = 1; i < n; i++) {
      char p = s[i - 1], c = s[i];
      if (p == 'R' && p == c && !vis[i - 1]) {
        ans++;
        vis[i - 1] = 1;
        vis[i] = 1;
      } else if (c == 'B')
        ans++;
    }

    cout << ans << endl;
  }
}
