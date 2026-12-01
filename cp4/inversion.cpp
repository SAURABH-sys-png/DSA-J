#include <bits/stdc++.h>
using namespace std;

// Merges a[st..mid] and a[mid+1..end]; returns inversions across the halves.
long long merge_and_count(vector<int> &a, vector<int> &tmp, int st, int mid,
                          int end) {
  int l = st, r = mid + 1, k = st;
  long long inv = 0;

  while (l <= mid && r <= end) {
    if (a[l] <= a[r]) { // <= : equal elements are NOT inversions
      tmp[k++] = a[l++];
    } else {
      tmp[k++] = a[r++];
      inv += mid - l + 1; // a[r] is smaller than all remaining left elements
    }
  }
  while (l <= mid)
    tmp[k++] = a[l++];
  while (r <= end)
    tmp[k++] = a[r++];

  copy(tmp.begin() + st, tmp.begin() + end + 1, a.begin() + st);
  return inv;
}

long long sort_and_count(vector<int> &a, vector<int> &tmp, int st, int end) {
  if (st >= end)
    return 0;
  int mid = st + (end - st) / 2;
  long long inv = 0;
  inv += sort_and_count(a, tmp, st, mid);
  inv += sort_and_count(a, tmp, mid + 1, end);
  inv += merge_and_count(a, tmp, st, mid, end);
  return inv;
}

long long countInversions(vector<int> a) { // by value: original stays unsorted
  vector<int> tmp(a.size());
  return sort_and_count(a, tmp, 0, (int)a.size() - 1);
}

int main() {
  vector<int> a = {199, 1, 2, 3, 4, 5, 6, 1};
  cout << "Minimum bubble swaps = " << countInversions(a) << "\n"; // 12
}
