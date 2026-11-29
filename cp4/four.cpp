#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

int main() {
  int n, c;
  cin >> n, c;
  vector<int> arr(n);
  for (auto &x : arr)
    cin >> x;

  cout << binary_search(arr.begin(), arr.end(), c) << endl;
}
