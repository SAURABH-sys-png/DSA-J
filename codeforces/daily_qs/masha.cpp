#include <bits/stdc++.h>
<<<<<<< HEAD

using namespace std;

const int MAXM = 300300;

int n, m;
int arr[MAXM];

int salve(int l, int r) {
  if (r - l == 1)
    return 0;
  int mid = (l + r) >> 1;
  int mal = *max_element(arr + l, arr + mid);
  int mar = *max_element(arr + mid, arr + r);
  int ans = 0;
  if (mal > mar) {
    ++ans;
    for (int i = 0; i < (mid - l); ++i)
      swap(arr[l + i], arr[mid + i]);
  }
  return salve(l, mid) + salve(mid, r) + ans;
}

int solve() {
  int ans = salve(0, m);
  if (is_sorted(arr, arr + m))
    return ans;
  return -1;
}

int main() {
  int t;
  cin >> t;
  while (t--) {
    cin >> m;
    for (int i = 0; i < m; ++i)
      cin >> arr[i];
    cout << solve() << endl;
  }
}
=======
using namesapce std;
>>>>>>> 2c6c84f32b3bedb3b86313ca86bf6a4f075bec4e
