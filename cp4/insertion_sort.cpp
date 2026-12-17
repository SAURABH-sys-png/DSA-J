#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void pt(int a[], int n) {
  for (int i = 0; i < n; i++)
    cout << a[i] << ' ';
  cout << endl;
}
void insertion_sort(int a[], int n) {
  int i, j, tmp;
  for (i = 1; i < n; i++) {
    tmp = a[i];
    j = i - 1;
    while ((tmp < a[j]) && (j >= 0)) {
      a[j + 1] = a[j];
      j--;
      // pt(a, n);
    }
    a[j + 1] = tmp;
    pt(a, n);
  }
}

void solve() {
  int n;
  cin >> n;
  int a[n];
  for (auto &x : a)
    cin >> x;
  cout << "Pre sorted array :" << endl;
  pt(a, n);
  cout << "Sorting :" << endl;
  insertion_sort(a, n);
  cout << "Final sorted array : " << endl;
  pt(a, n);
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
