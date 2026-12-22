#include <bits/stdc++.h>
#include <numeric>
using namespace std;
using ll = long long;
#define vi vector<int>

void solve() {
  int n;
  cin >> n;
  vector<int> h(n);
  for (auto &x : h)
    cin >> x;
  vi ans;

  for (int s = 0; s < n; s++) {
    vi wf(n), wb(n), w(n);
    for (int i = 1; i < n; i++)
      wf[(s + i) % n] = max(wf[(s + i - 1) % n], h[(s + i - 1) % n]);
    for (int i = 1; i < n; i++)
      wb[(s + n - i) % n] = max(wb[(s + n - i + 1) % n], h[(s + n - i) % n]);
    for (int i = 0; i < n; i++)
      w[i] = min(wf[i], wb[i]);
    cout << accumulate(w.begin(), w.end(), 0ll) << " ";
  }
  cout << endl;
}

int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio();
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}
