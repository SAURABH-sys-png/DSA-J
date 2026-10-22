#include <bits/stdc++.h>
using namespace std;

void solve(){
  string s1,s2;cin >> s1 >> s2;
  if(s1[0]=='A'&&s2[1]=='D' || s1[0]=='D'&&s2[1]=='A'){cout << "No" << '\n';}
  else if(s1[1]=='A'&&s2[0]=='D' || s1[1]=='D'&&s2[0]=='A'){
    cout << "No" << '\n';
  }
  else {
    cout << "Yes" << '\n';
  }

  return;
} 

int main(){
  solve();
  return 0;
}
