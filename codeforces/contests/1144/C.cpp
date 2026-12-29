#include <bits/stdc++.h>
using namespace std;

struct Node {
  int lo = INT_MAX, hi = INT_MIN;
};

void refresh(const vector<int> &a, vector<Node> &t, int i) {
  if (i < 0 || i + 1 >= (int)a.size())
    return;
  int p = t.size() / 2 + i;
  t[p] = {min(a[i], a[i + 1]), max(a[i], a[i + 1])};
  for (p /= 2; p; p /= 2)
    t[p] = {min(t[2 * p].lo, t[2 * p + 1].lo),
            max(t[2 * p].hi, t[2 * p + 1].hi)};
}

void op1(vector<int> &a, vector<Node> &t) {
  int pos, val;
  cin >> pos >> val;
  a[pos - 1] = val;
  refresh(a, t, pos - 2); // previous pair
  refresh(a, t, pos - 1); // current pair
}

void op2(const vector<Node> &t) {
  int k;
  cin >> k;
  auto has = [&](int p) { return t[p].lo <= k && k <= t[p].hi; };
  if (!has(1)) {
    cout << -1 << '\n';
    return;
  }
  int p = 1, leaves = t.size() / 2;
  while (p < leaves)
    p = has(2 * p) ? 2 * p : 2 * p + 1;
  cout << p - leaves + 1 << '\n';
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int tc;
  cin >> tc;
  while (tc--) {
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (auto &x : a)
      cin >> x;

    int leaves = 1;
    while (leaves < n)
      leaves *= 2;
    vector<Node> t(2 * leaves);
    for (int i = 0; i + 1 < n; i++)
      refresh(a, t, i);

    while (q--) {
      int op;
      cin >> op;
      if (op == 1)
        op1(a, t);
      else
        op2(t);
    }
  }
}
