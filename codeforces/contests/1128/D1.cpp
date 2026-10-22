#include <bits/stdc++.h>
using namespace std;


void solve(){
  int n,m;
  cin >> n >> m;
  if(n==1){
    cout << 0 << '\n';
    return;
  }
  int ans = (n+1)/2;
  cout << ans << '\n';
  for(int i = 1;i<=ans;i++){
    cout << max(1,2*i-2) << ' ' << min(2*i,n-1) << '\n';
  }

  return;
}

int main(){
  int t;
  cin >> t;
  while(t--){
    solve();
  }
}
