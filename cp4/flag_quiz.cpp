#include <bits/stdc++.h>
using namespace std;

int main() {
  string s;
  cin >> s;
  int n;
  cin >> n;
  unordered_map<string, int> pt1, pt2, pt3;

  while (n--) {
    string line;
    cin >> line;
    stringstream ss(line);
    vector<string> parts;
    while (getline(ss, line, ','))
      parts.push_back(line);
    pt1[parts[0]]++;
    pt2[parts[1]]++;
    pt3[parts[2]]++;
  }
  string ans = "";
  string a1, a2, a3;
  int l1 = 0, l2 = 0, l3 = 0;
  for (auto &[str, cnt] : pt1) {
    if (cnt < l1) {
      a1 = str;
      cnt = l1;
    }
  }
  for (auto &[str, cnt] : pt2) {
    if (cnt < l2) {
      a2 = str;
      cnt = l2;
    }
  }
  for (auto &[str, cnt] : pt3) {
    if (cnt < l3) {
      a3 = str;
      cnt = l3;
    }
  }
  ans = a1 + ',' + a2 + ',' + a3;
  cout << ans << endl;
}
