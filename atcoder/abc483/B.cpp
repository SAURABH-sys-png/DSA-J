#include <bits/stdc++.h>
#include <cmath>
#include <utility>
using namespace std;

int main() {
  int n, q;
  cin >> n >> q;
  vector<int> arr(n);
  // iota(arr.begin(), arr.end(), 1);
  for (int i = 0; i < n; i++) {
    arr[i] = i + 1;
  }
  for (int i = 0; i < q; i++) {
    int qry;
    cin >> qry;
    for (int i = 0; i < qry; i++) {
      arr[i] = -arr[i];
    }
    for (int i = 0; i < qry / 2; i++) {
      swap(arr[i], arr[qry - i - 1]);
    }
  }
  for (auto &x : arr)
    cout << x << ' ';
  return 0;
}
