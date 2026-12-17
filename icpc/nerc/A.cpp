#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
#include <string>
using namespace std;

void flip(string &a, int idx) { a[idx] = (a[idx] == '1') ? '0' : '1'; }

bool can_press(const string &a, int idx, const string &prc) {
  if (idx < 0 || idx >= (int)prc.size())
    return false;
  if (prc[idx] == 'S')
    return a[idx] == a[idx + 1];
  if (prc[idx] == 'D')
    return a[idx] != a[idx + 1];
  return false;
}

bool is_flipable(string &a, int idx, const string &prc) {
  if (idx >= (int)a.size() - 1)
    return false;

  // If switch idx is currently pressable, press it.
  if (can_press(a, idx, prc)) {
    flip(a, idx);
    flip(a, idx + 1);
    return true;
  }

  // Otherwise try to make switch idx pressable via the right side, then press
  // it.
  if (is_flipable(a, idx + 1, prc) && can_press(a, idx, prc)) {
    flip(a, idx);
    flip(a, idx + 1);
    return true;
  }

  return false;
}

bool is_achieve(string &a, const string &b, int idx, const string &prc) {
  if (a == b)
    return true;
  if (idx >= (int)a.size() - 1)
    return false;

  if (a[idx] == b[idx]) {
    if (is_achieve(a, b, idx + 1, prc))
      return true;
  }

  // Try flipping at idx and backtracking if it does not lead to b.
  string backup = a;
  if (is_flipable(a, idx, prc)) {
    if (is_achieve(a, b, idx + 1, prc))
      return true;
    a = backup;
  }

  return false;
}

void solve() {
  int n;
  string s, st, end;
  cin >> n >> s >> st >> end;
  if (is_achieve(st, end, 0, s))
    cout << "YES\n";
  else
    cout << "NO\n";
}

void flip_flop() {
  int n;
  string s, a, b;
  cin >> n >> s >> a >> b;

  int t = 0;
  for (int i = 0; i < n - 1; i++) {
    if (a[i] == b[i] && t == 0)
      continue;
    if (s[i] == 'S' && a[i] == a[i + 1])
  }
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
