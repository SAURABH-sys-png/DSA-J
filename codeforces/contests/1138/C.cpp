#include <bits/stdc++.h>
#include <ios>
using namespace std;
#define ll long long

string prf(string sd) {
  string ans = "";
  if (sd.size() == 0)
    return sd;
  if (sd == "00" || sd == "11")
    return ans;
  else if (sd == "10")
    return "01";
  else if (sd == "01")
    return "10";
  else if (sd == "1")
    return "0";
  else if (sd == "0")
    return "1";

  int ptr1 = 0;
  int ptr2 = sd.size() - 1;
  while (ptr1 < ptr2) {
    if (sd[ptr1] == sd[ptr2] && (ptr2 - ptr1) > 1) {
      return prf(prf(sd.substr(ptr1 + 1, ptr2 - ptr1 - 1)) +
                 sd.substr(ptr2 + 1));
    } // i jst need a sub part from i+1 till j-1
    if (sd[ptr1] == sd[ptr2] && (ptr2 - ptr1) == 1) {
      return prf(sd.substr(ptr2 + 1));
    }
    ptr2--;
  }
  // now we at the ptr1
  return prf(sd[ptr1] + prf(sd.substr(ptr1 + 1)));
}
void solve() {
  ll n;
  cin >> n;
  string s;
  cin >> s;
  string sx = prf(s);
  int sz = sx.size();
  if (sz == 0)
    cout << "YES" << endl;
  else
    cout << "NO" << endl;
  return;
}

int main() {
  cin.tie(nullptr);
  ios_base::sync_with_stdio(false);

  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
