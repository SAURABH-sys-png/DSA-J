#include <algorithm>
#include <bits/stdc++.h>
#include <vector>
using namespace std;

// merge sort
int cnt_while_sorting(vector<int> &arr, vector<int> &final) {
  int moves = 0;
  int n = arr.size();

  for (int i = 0; i < n - 1; i++) {
    for (int j = 0; j < n - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap(arr[j], arr[j + 1]);
        moves++;
      }
    }
  }
  return moves;
}

void solve() {
  int n;
  cin >> n;
  vector<int> final(n), arr(n);
  for (auto &x : arr)
    cin >> x;
  for (auto &x : final)
    cin >> x;

  cout << "ans :" << cnt_while_sorting(arr, final) << endl;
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
