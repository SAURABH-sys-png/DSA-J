#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;cin >> n;
  string s;cin >> s;
  int cnt_op = 0;
  int cnt_cl =0;
  for(auto&ch : s){
    if(ch==')')cnt_op++;
    else {
      cnt_cl++;
    }
  }
  if(cnt_cl==cnt_op)cout<<"YES" << '\n';
  else cout << "NO" << '\n';
  return;
}

int main(){
  int t;cin >> t;
  while(t--)solve();
  return 0;
}
