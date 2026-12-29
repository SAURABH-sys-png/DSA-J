#include <bits/stdc++.h>
#include <iostream>
using namespace std;
using ll = long long;
#define vi vector<int>
#define vl vector<ll>
#define vii vector<vector<int>>

void solve(int a, int d, int r, int l, int k) {

  bool flg = 0;
  int idx = 0;
  for (int i = 0; i < k; i++) {
    int tmp = a + (i * d);
    if (tmp >= r && tmp <= l && !flg) {
      flg = 1;
      idx = i;
    }
  }
  if (flg) {
    int st = l + 1;
    cout << (st + (k - idx - 1) * d) << endl;
  } else
    cout << (a + (k - 1) * d) << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--) {
    // inputs
    int first_bell, diff, rht, lft, kth;
    cin >> first_bell >> diff >> rht >> lft >> kth;

    solve(first_bell, diff, rht, lft, kth);
  }

  return 0;
}
