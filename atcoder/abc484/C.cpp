#include <bits/stdc++.h>
#include <filesystem>
using namespace std;

int main() {
  int n;
  cin >> n;
  vector<int> arr(n), target(n);
  for (auto &x : arr)
    cin >> x;
  for (auto &x : target)
    cin >> x;

  int ptr1 = 0;
  int ptr2 = 0;

  int removed = -1;
  for (int i = 0; i < n; i++) {
    if (arr[ptr1] == target[i]) {
      ptr1++;
      continue;
    }
    if (removed == -1) {
      removed = arr[i];
      ptr1++;
      if (i == n - 1) {
        cout << -1 << endl;
        break;
      }
      if (arr[ptr1] == target[i]) {
        continue;
      } else {
        cout << -1 << endl;
        break;
      }
    }

    if (removed == target[i]) {
      ptr2++;
    }
  }

  return 0;
}
