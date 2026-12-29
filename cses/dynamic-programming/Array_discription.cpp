#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define MOD 1000000007
void solve(ll n, ll m, vector<ll> &a) {
  vector<vector<ll>> dp(n, vector<ll>(m + 2, 0));

  for (ll i = 0; i < n; i++) {
    if (i == 0) {
      if (a[i] == 0) {
        for (ll j = 1; j <= m; j++)
          dp[i][j] = 1;

      } else
        dp[i][a[i]] = 1;

    } else {
      if (a[i] == 0) {
        for (ll j = 1; j <= m; j++)
          dp[i][j] = (dp[i - 1][j - 1] + dp[i - 1][j] + dp[i - 1][j + 1]) % MOD;
      } else {
        dp[i][a[i]] =
            (dp[i - 1][a[i] - 1] + dp[i - 1][a[i]] + dp[i - 1][a[i] + 1]) % MOD;
      }
    }
  }

  ll ans = 0LL;
  for (ll v = 1; v <= m; v++) {
    ans = (ans + dp[n - 1][v]) % MOD;
  }

  cout << ans << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int n, m;
  cin >> n >> m;
  vector<ll> a(n);
  for (auto &x : a)
    cin >> x;
  solve(n, m, a);
}
