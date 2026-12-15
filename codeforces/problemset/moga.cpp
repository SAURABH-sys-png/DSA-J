#include <bits/stdc++.h>
using namespace std;

void solve() {
  int n;
  cin >> n;
  vector<int> ans;
  int cp = 0;
  int tmp = 0;
  for (int i = 0; i < n; i++) {
    int k;
    cin >> k;
    if (k >= 0)
      tmp++;
    else if (cp == 2) {
      ans.push_back(tmp);
      cp = 1;
      tmp = 1;
    } else {
      tmp++;
      cp++;
    }
  }

  if (tmp)
    ans.push_back(tmp);
  cout << ans.size() << endl;
  for (auto &x : ans)
    cout << x << ' ';
  cout << endl;
}

int main() { solve(); }
