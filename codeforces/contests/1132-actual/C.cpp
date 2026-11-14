#include <algorithm>
#include <bits/stdc++.h>
#include <ios>
#include <system_error>
#include <vector>
using namespace std;
#define ll long long
using u32 = unsigned int;
#define vii vector<int, int>
#define vll vector<long long, long long>

void solve() {
  int n, k;
  cin >> n >> k;
  pmr::vector<long long> arr(n);
  for (auto &x : arr)
    cin >> x;

  sort(arr.begin(), arr.end());
  rotate(arr.begin(), arr.begin() + (n - k), arr.begin() + (n - k) + 1);
  ll sum = arr[0];

  for (int i = 1; i < (n - k + 1); i++) {
    double avg = (double)sum / i;
    if (arr[i] >= avg) {
      cout << "NO" << '\n';
      return;
    }
    sum += arr[i];
  }
  cout << "YES" << '\n';
  for (auto &x : arr)
    cout << x << ' ';
  cout << '\n';

  return;
}

int main() {
  cin.tie(nullptr);
  ios_base::sync_with_stdio(false);
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}
