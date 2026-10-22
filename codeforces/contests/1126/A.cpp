#include <bits/stdc++.h>
using namespace std;


void solve(){
  int a,b;
  cin >> a >> b;
  if(abs(b) - abs(a) > 1){cout << -1 << '\n';return;}

  if((a+b)&1){
    std::cout << a+1 << '\n';
    return;
  }
  else {
    cout << a << '\n';
  }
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
