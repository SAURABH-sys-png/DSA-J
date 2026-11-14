#include <bits/stdc++.h>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
#define ll long long
using u32 = unsigned int;

#define forn(i, n) for (int i = 0; i < int(n); i++)

void solve() {
  int n;
  cin >> n;
  pmr::vector<vector<int>> arr(n);

  int tmp = n - 1;
  while (tmp--) {
    int a, b;
    cin >> a >> b;
    arr[a - 1].push_back(b - 1);
    arr[b - 1].push_back(a - 1);
  }

  if (n % 2 == 0) {
    cout << n + 1 << '\n';
    return;
  }
  if (n & 1) {
    // if it is odd
    // first candidate is n itlsef
    int ans = n;
    for (int k : {n + 1, n + 2}) {
      int u = k == n + 1 ? n / 2 : 0;
      vector<int> clr(n, -1);
      queue<int> q;
      clr[u] = 0;
      int c = 1;
      forn(i, n) if (clr[i] == -1) {
        q.push(i);
        clr[i] = c;
        while (!q.empty()) {
          int v = q.front();
          q.pop();
          for (int u : arr[v])
            if (clr[u] == -1) {
              clr[u] = c;
              q.push(u);
            }
        }
        ++c;
      }
      bool any = false;
      for (int i = 1; i <= n; ++i)
        if (k - i <= n && k - i != i)
          any |= clr[i - 1] != clr[k - i - 1];
      if (any)
        ans = k;
    }
    cout << ans << '\n';
  }

  return;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
