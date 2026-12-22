#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void solve(int m, int k, vector<pair<int, int>> &a, vector<int> &fq) {
  ll ans = 0LL;
  vector<int> delta(fq.begin() + 1, fq.end());
  sort(delta.begin(), delta.end());
  for (int i = 0; i < m; i++) {
    int l = lower_bound(delta.begin() + 1 + i, delta.end(), k - delta[i]) -
            delta.begin();
    ans += m - l;
  }

  for (auto &x : a) {
    if (x.first > x.second)
      swap(x.first, x.second);
  }
  sort(a.begin(), a.end());

  for (int i = 0; i < m;) {
    int j = i;
    while (j < m && a[j] == a[i])
      j++;

    int x = a[i].first, y = a[i].second, o = j - i;
    if (fq[x] + fq[y] >= k && fq[x] + fq[y] - o < k)
      ans--;
    i = j;
  }

  cout << ans << endl;
}
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int m, k;
  cin >> m >> k;
  vector<pair<int, int>> a(m);
  vector<int> fq(m + 1, 0);
  for (auto &x : a) {
    int i, j;
    cin >> i >> j;
    fq[i]++;
    fq[j]++;
    x = {i, j};
  }

  solve(m, k, a, fq);
  return 0;
}
