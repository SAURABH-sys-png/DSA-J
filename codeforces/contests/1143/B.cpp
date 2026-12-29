#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define vi vector<int>

void solve(vector<string> &s) {
  int m = s[0].size();
  vector<bool> prev(m, false);
  for (auto &str : s) {
    for (int i = 0; i < m; i++) {
      if (str[i] == '#')
        prev[i] = true;
      else if (str[i] == '.' && prev[i]) {
        cout << "NO" << endl;
        return;
      }
    }
  }

  cout << "YES" << endl;
}
int main() {
  cin.tie(NULL);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    int n, m;
    cin >> n >> m;
    vector<string> mat(n);
    for (auto &str : mat)
      cin >> str;

    sort(mat.rbegin(), mat.rend());

    // now just check for the conditions
    solve(mat);
  }
}
