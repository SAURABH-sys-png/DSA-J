#include <bits/stdc++.h>
using namespace std;
#define ll long long



ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }


void solve(){
  ll a,b;
  cin>> a>>b;

  if(a<0&&b<0){
    std::cout << abs(b-a) << '\n';return;
  }
  else if(a>0&&b>0){
    cout << abs(b-a) << '\n';return;
  }
  else if(a==0&&b==0){
    cout<< 0<<'\n';return;
  }
  else {
    a = abs(a);b = abs(b);
    if(a==b){cout<<0<<'\n';return;}
    ll sh = min(a,b);
    ll gt = max(a,b);
    sh++;
    cout<<abs(gt-sh) << '\n';return;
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
