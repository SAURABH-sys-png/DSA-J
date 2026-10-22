#include <bits/stdc++.h>
using namespace std;


void solve(){
  int a,b;
  cin >> a >>b;


  if(b>=a){cout << -1 << '\n';return;}


  int i  = 1;

  while(b-i < a-2*i && b-i > 0){i++;}


  cout << i << '\n';return;


}

int main(){
  int t;
  cin >>t;
  while(t--){
    solve();
  }
}
