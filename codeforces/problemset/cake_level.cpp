#include <bits/stdc++.h>
#include <cstddef>
#include <ios>
using namespace std;

void solve() {
  long long n;
  cin >> n;
  vector<long long> arr(n);
  for (auto &x : arr)
    cin >> x;

  long long sm = 0;
  vector<long long> ans;
  long long temp = arr[0];
  for (long long i = 0; i < n; i++) {
    sm += arr[i];
    long long tmp = sm / (i + 1);
    tmp = min(tmp, temp);
    temp = tmp;
    ans.push_back(tmp);
  }

  for (auto &x : ans)
    cout << x << ' ';
  return;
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
