#include <bits/stdc++.h>
using namespace std;


void solve(){
  int n;cin >> n;
  bool flag  =0;
  int smlst = INT_MAX;
  int lrgst = 0;
  vector<int> arr(n);for(auto&x:arr){cin >> x;smlst = min(smlst,x);lrgst = max(lrgst,x);if(x==0){flag =1;}}
  if(flag){
    cout << n << '\n';
    return;
  }

  if(smlst > n){
    cout << 0 << '\n';return;
  }
  else if(smlst==n){
    cout << 0 << '\n';return;
  }
  else if(smlst==lrgst && n>smlst){
    cout << n << '\n';
    return;
  }
  cout << n << '\n';
  return;
}

int main(){
  int t;
  cin >> t;
  while(t--){
    solve();
  }
  return 0;
}
