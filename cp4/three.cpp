#include <bits/stdc++.h>
#include <cstdio>
using namespace std;

int main() {
  int n;
  scanf("%d", &n);
  vector<int> arr(n);
  for (auto &x : arr)
    cin >> x;
  sort(arr.begin(), arr.end());
  for (auto &x : arr)
    cout << x << ' ';
  cout << '\n';
  return 0;
}
