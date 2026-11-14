#include <algorithm>
#include <bits/stdc++.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

void solve() {
  int n;
  cin >> n;
  std::pmr::vector<int> arr(n);
  for (auto &x : arr)
    cin >> x;
  pair<int, int> second_lg = {0, 0};
  pair<int, int> largest = {0, 0};
  int diff_mod_lg = 0, diff_mod_sec_lg = 0;

  for (int i = 0; i < n - 1; i++) {
    if (abs(arr[i] - arr[i + 1]) > diff_mod_lg) {
      diff_mod_lg = abs(arr[i] - arr[i + 1]);
      second_lg = largest;
      largest = {i, i + 1};
    } else if (abs(arr[i] - arr[i + 1]) > diff_mod_sec_lg) {
      diff_mod_sec_lg = abs(arr[i] - arr[i + 1]);
      second_lg = {i, i + 1};
    }
  }
  int ans = diff_mod_lg;
  int st = min(largest.first, second_lg.first);
  int end = max(largest.second, second_lg.second);
  for (int i = st + 1; i < end; i++)
    arr[i] *= 2;
  st++;
  end--;
  while (st < end) {
    swap(arr[st], arr[end]);
    st++;
    end--;
  }
  int tmp_ans = 0;
  for (int j = 0; j < n - 1; j++) {
    if (abs(arr[j] - arr[j + 1]) > tmp_ans) {
      tmp_ans = abs(arr[j] - arr[j + 1]);
    }
  }
  if (tmp_ans == ans) {
    int larger = max(arr[largest.first], arr[largest.second]);
    int smaller = min(arr[largest.first], arr[largest.second]);
    tmp_ans = abs(larger - (2 * smaller));
  }
  cout << min(tmp_ans, ans) << '\n';
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
