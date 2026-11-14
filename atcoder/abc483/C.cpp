#include <bits/stdc++.h>
#include <vector>
using namespace std;
#define ll long long

void solve() {
  int n, m;
  cin >> n >> m;
  vector<ll> arr(n, 0);
  vector<vector<ll>> matrix(n, vector<ll>(n, 0));
  for (int itr = 0; itr < m; itr++) {
    int a, b;
    cin >> a >> b;
    arr[a]++;
    matrix[b][a]++;
  }
}
int main() {
  solve();
  return 0;
}
