#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void insertion_sort(vector<int> &a) {
  int n = a.size();
  for (int i = 1; i < n; i++) {
    int tmp = a[i];
    int j = i - 1;
    while ((j >= 0) && (a[i] > tmp)) {
      a[i + 1] = a[i];
      i--;
    }
    a[i + 1] = tmp;
  }
}

void solve() {
  int n;
  cin >> n;
  vector<int> a(n);
  for (auto &x : a)
    cin >> x;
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
