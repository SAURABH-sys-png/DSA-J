#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int bs(int x, vector<int> &arr) {
  int sz = arr.size();
  int st = 0;
  int end = sz - 1;
  int mid = (st + end) / 2;
  sort(arr.begin(), arr.end());

  while (st <= end) {
    mid = (st + end) / 2;
    if (arr[mid] == x)
      return mid;
    else if (x > arr[mid])
      st = mid + 1;
    else
      end = mid - 1;
  }
  return -1;
}

int main() {
  int n;
  cin >> n;
  vector<int> arr(n);
  for (auto &x : arr)
    cin >> x;

  int posi;
  cin >> posi;
  int idx = bs(posi, arr);
  cout << idx << '\n';
  return 0;
}
