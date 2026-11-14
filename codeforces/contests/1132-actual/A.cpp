#include <bits/stdc++.h>
#include <ios>
using namespace std;
#define ll long long
using u32 = unsigned int;
#define vii vector<int, int>
#define vll vector<ll, ll>

void solve() {
  int n;
  cin >> n;
  int res = (n % 2 == 0) ? (n * n) / 4 : ((n + 1) / 2) * (n / 2);
  cout << res << '\n';
  return;
}

int main() {
  cin.tie(nullptr);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
