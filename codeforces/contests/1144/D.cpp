#include <bits/stdc++.h>
using namespace std;

using ll = long long;

void op1(vector<int> &a, set<pair<int, int>> &bt) {
  int pn, val;
  cin >> pn >> val;
  int idx = pn - 1;
  bt.erase({a[idx], idx});
  a[pn - 1] = val;
  bt.insert({a[idx], val});
  // find the pair whihc has pn-1 as the idxor bt.find(..,pn-1)
  // pairt ka first has to be changed
}

void op2(const vector<int> &a, const set<pair<int, int>> &bt, int x) {
  if (a.size() < 2 || x < bt.begin()->first || x > bt.rbegin()->first) {
    cout << -1 << '\n';
    return;
  }
  int l = bt.begin()->second;  // position of the min, a[l] <= x
  int r = bt.rbegin()->second; // position of the max, a[r] >= x
  while (abs(l - r) > 1) {
    int mid = (l + r) / 2;
    if (a[mid] <= x)
      l = mid;
    else
      r = mid;
  }
  cout << min(l, r) + 1 << '\n';
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    int sz, no;
    cin >> sz >> no;
    vector<int> a(sz);
    set<pair<int, int>> bt;

    for (int i = 0; i < sz; i++) {
      int val;
      cin >> val;
      bt.insert({val, i});
    }

    for (int i = 0; i < no; i++) {
      int op;
      cin >> op;
      if (op == 1) {
        // updating the value pair
        op1(a, bt);
      } else {
        // binary search on the set for th eval
        int x;
        cin >> x;
        op2(a, bt, x);
      }
    }
  }
}
