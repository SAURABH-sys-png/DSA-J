#include <bits/stdc++.h>
#include <unordered_map>
using namespace std;

void solve() {
  int n, k;
  cin >> n >> k;
  vector<int> a(n);
  for (auto &x : a)
    cin >> x;

  int tmp1 = 0;
  int ans = 0;

  for (int bit = 19; bit >= 0; bit--) {
    int tmp2 = tmp1 | (1 << bit);
    unordered_map<int, int> mp;
    bool flag = false;

    for (auto &x : a) {
      mp[x & tmp2]++;

      if (mp[x & tmp2] >= k) {
        flag = true;
        break;
      }
    }

    if (flag) {
      tmp1 |= tmp2;
    } else {
      ans |= (1 << bit);
    }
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
