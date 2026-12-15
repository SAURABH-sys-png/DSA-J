#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve() {
  ll n, k;
  cin >> n >> k;
  ll bn = 1LL << n;

  if (k > n + 1) {
    cout << "NO\n";
    return;
  }

  if (k == 1 && n <= 1) { // one-element answer {2^n}
    cout << "YES\n1\n" << bn << '\n';
    return;
  }

  ll s = max(k - 1, 1LL);
  vector<ll> ans;
  ll num = 1;
  for (ll i = 0; i < s; i++) {
    ans.push_back(num);
    num = (i == 0) ? 3 : num * 2;
  }

  auto last = [&]() { return (1LL << (ans.size() - 1)) ^ bn; };
  while ((ll)ans.size() <= n &&
         !(last() % ans.back() == 0 && last() > ans.back()))
    ans.push_back(ans.back() * 2);

  if ((ll)ans.size() > n) {
    cout << "NO\n";
    return;
  }
  ans.push_back(last());

  cout << "YES\n" << ans.size() << '\n';
  for (auto &x : ans)
    cout << x << ' ';
  cout << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;
  cin >> t;
  while (t--)
    solve();
}
