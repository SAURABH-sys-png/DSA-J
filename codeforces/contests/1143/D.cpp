#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int p(int x) {
  int ans = 0;
  for (int i = 1; i * i <= x; i *= 2) {
    if (x % i == 0)
      ans = i;
  }
  return ans;
}
void solve() {
  int n;
  cin >> n;
  unordered_map<int, int> mp;
  vector<int> vis;
  for (int i = 0; i < n; i++) {
    int x;
    cin >> x;
    if (mp[x]++ == 0)
      vis.push_back(x);
  }
  sort(vis.begin(), vis.end());
  ll ans = 0;

  for (int v : vis) {
    int x = v;
    int tmp = mp[x] - 1;
    int itr = 0;
    while (tmp > 0) {
      ans += tmp;
      int key = x + p(x);
      mp[key] += tmp;
      tmp = mp[key] - 1;
      mp[key] = 1; // one stays, the rest move on
      x = key;
    }
  }

  cout << ans << '\n';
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
