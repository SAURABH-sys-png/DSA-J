#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int interplation_search(int val, vector<int> &a) {
  int n = a.size();
  int st = 0, end = n - 1;
  int mid;
  while (st <= end) {
    mid = (end - st) * ((val - a[st]) / (a[end] - a[st]));
    if (val == a[mid])
      return mid;
    else if (val > a[mid])
      st = mid + 1;
    else
      end = mid - 1;
  }
  return -1;
}

int main() { return 0; }
