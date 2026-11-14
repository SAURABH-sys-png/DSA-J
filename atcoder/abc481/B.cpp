#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n,k;cin >> n>>k;
  int ans = 0;

  vector<int> arr(n);
  for(auto&x :arr){cin >> x;if(x==k)ans++;}
  
  for(int i = 0;i<n-1;i++){
    int lw = arr[i];int ab = arr[i+1];
    if(k>lw && k< ab || k> ab && k <lw)ans++;
  }
  cout << ans << '\n';
}

int main(){
  solve();
  return 0;
}
