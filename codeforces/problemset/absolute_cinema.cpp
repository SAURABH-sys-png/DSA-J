#include <bits/stdc++.h>
#include <climits>
using namespace std;

long long greator(long long a, long long b) {
  long long ans = (a > b) ? a : b;
  return ans;
}
long long smaller(long long a, long long b) {
  long long ans = (a > b) ? b : a;
  return ans;
}
int main() {
  int t;
  cin >> t;
  while (t--) {
    long long n;
    cin >> n;
    vector<long long> arr1(n), arr2(n);
    for (auto &x : arr1)
      cin >> x;
    for (auto &x : arr2)
      cin >> x;

    long long ans = 0;
    long long maxima = LLONG_MIN;
    for (long long i = 0; i < n; i++) {
      ans += greator(arr1[i], arr2[i]);
      maxima = greator(maxima, smaller(arr1[i], arr2[i]));
    }
    cout << ans + maxima << '\n';
  }
  return 0;
}
