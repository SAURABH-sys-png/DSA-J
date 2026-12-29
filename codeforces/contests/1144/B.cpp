#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve(ll n, ll m, ll l1, ll l2) {
  ll cd1 = l2 - l1 - 1;
  ll cd2 = l1 - l2 - 1;
  if (cd1 >= 0)
    cout << "Fish" << '\n';
  else if (cd2 >= 0)
    cout << "Cat" << '\n';
  else {
    ll ta = (n - (l1 + 1)) / (-cd1) + 1;
    ll tb = (m + l1 - (l2 + 1)) / (-cd2) + 1;
    cout << ((ta <= tb) ? "Cat\n" : "Fish\n");
  }
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  ll t;
  cin >> t;
  while (t--) {
    ll n, m, l1, r1, l2, r2;
    cin >> n >> m >> l1 >> r1 >> l2 >> r2;
    if (l1 + 1 > n) {
      cout << "Cat" << endl;
      continue;
    } else if (l2 - l1 + 1 > m) {
      cout << "Fish" << endl;
      continue;
    }
    solve(n, m, l1, l2);
  }
}
