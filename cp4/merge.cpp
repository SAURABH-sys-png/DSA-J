#include <algorithm>
#include <bits/stdc++.h>
#include <ctime>
#include <utility>
using namespace std;

void merge(vector<int> &a, int st, int mid, int end) {
  vector<int> tmp;
  int left = st;
  int right = mid + 1;

  while (left <= mid && right <= end) {
    if (a[left] <= a[right]) {
      tmp.push_back(a[left]);
      left++;
      continue;
    }
    tmp.push_back(a[right]);
    right++;
  }

  while (left <= mid) {
    tmp.push_back(a[left]);
    left++;
  }
  while (right <= end) {
    tmp.push_back(a[right]);
    right++;
  }
  for (int i = st; i <= end; i++)
    a[i] = tmp[i - st];
}

void mS(vector<int> &a, int low, int high) {
  if (low == high)
    return;
  int mid = (high + low) / 2;
  mS(a, low, mid);
  mS(a, mid + 1, high);
  merge(a, low, mid, high);
}
void mergersort(vector<int> &a) { mS(a, 0, a.size() - 1); }

int main() {
  vector<int> a = {12, 13, 1, 2, 3, 5, 6, 7, 8, 90, 199};
  mergersort(a);
  for (auto &x : a)
    cout << x << '\n';
  return 0;
}
