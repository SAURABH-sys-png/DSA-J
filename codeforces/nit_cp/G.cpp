// Live stream (proof): https://www.youtube.com/watch?v=_rokL5Rmsn4
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define vi vector<int>
#define vii vector<vector<int>>

// printintg functions
void pv(vector<int> &v) {
  for (auto &x : v)
    cout << x << ' ';
  cout << endl;
}
// ll compari
ll gt(ll a, ll b) { return ((a > b) ? a : b); }
ll sm(ll a, ll b) { return ((a > b) ? b : a); }

void solve() {
  int n;
  cin >> n;
  vector<int> a(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> a[i];

  vector<ll> l(n + 2, 0), g(n + 1, 0);
  vector<ll> b(n + 1, 0);
  for (int i = 1; i <= n; i++) {
    int v = a[i];
    if (v == 1)
      g[i] = i;
    else if (l[v - 1])
      g[i] = g[l[v - 1]];
    else
      g[i] = 0;

    b[i] = b[i - 1];
    if (g[i])
      b[i] = gt(b[i], b[g[i] - 1] + v);
    l[v] = i;
  }

  cout << b[n] << endl;
}
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
