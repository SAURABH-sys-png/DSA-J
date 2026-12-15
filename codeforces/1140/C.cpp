#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
using ll = long long;

void solv() {
  int n;
  ll k;
  cin >> n >> k;
  vector<ll> a(n);
  for (ll &x : a)
    cin >> x;

  if (n <= 1) {
    cout << '\n';
    return;
  }

  ll nxt = a[n - 1];
  string ans;
  ans.reserve(n - 1);

  for (int i = n - 2; i >= 0; --i) {
    ll mul = a[i] * k, add = a[i] + k, none = a[i];

    char op = (mul <= nxt)    ? '*'
              : (add <= nxt)  ? '+'
              : (none <= nxt) ? '-'
                              : '!';
    if (op == '!') {
      cout << -1 << '\n';
      return;
    }

    nxt = (op == '*') ? mul : (op == '+') ? add : none;
    ans.push_back(op);
  }

  reverse(ans.begin(), ans.end());
  cout << ans << '\n';
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while (t--) {
    solv();
  }
  return 0;
}
