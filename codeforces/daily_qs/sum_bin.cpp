#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    ll n;
    cin >> n;
    ll ans = 0LL;
    while (n > 0) {
      ans += n;
      n >>= 1;
    }
    cout << ans << endl;
  }
  return 0;
}
