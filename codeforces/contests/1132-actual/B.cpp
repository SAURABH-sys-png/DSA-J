#include <algorithm>
#include <cmath>
#include <ios>
#include <iostream>
#include <vector>
using namespace std;
using ll = long long;
using ull = unsigned long long;

void solve() {
  int n;
  cin >> n;

  vector<long long> pw(n);
  for (auto &p : pw)
    cin >> p;

  // Largest exponents first, so the greedy balances well.
  sort(pw.begin(), pw.end(), greater<long long>());

  ull sA = 0, sB = 0;
  for (auto &p : pw) {
    ull v = 1ULL << p; // exact, unlike pow(2, p) which is a double
    if (sA <= sB)
      sA += v; // put into the smaller group
    else
      sB += v;
  }

  cout << sA * sB << '\n';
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
