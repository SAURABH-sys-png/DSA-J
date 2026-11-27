#include <bits/stdc++.h>
#include <ios>
#include <numeric>
using namespace std;

void solve() {
  int n, a, b;
  cin >> n >> a >> b;
  vector<int> arr_a = {0};
  vector<int> arr_b = {0};
  int tmp_a = 1;
  int tmp_b = 1;

  while (true) {
    if (((tmp_a * a) % n) == 0)
      break;
    arr_a.push_back((tmp_a * a) % n);
    tmp_a++;
  }
  while (true) {
    if ((tmp_b * b) % n == 0)
      break;
    arr_b.push_back((tmp_b * b) % n);
    tmp_b++;
  }
  int res = 0;
  for (auto &x : arr_a) {
    for (auto &y : arr_b) {
      if (x == y)
        res++;
    }
  }
  cout << res << endl;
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
