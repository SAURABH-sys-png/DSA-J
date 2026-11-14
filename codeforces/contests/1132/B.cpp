#include <bits/stdc++.h>
using namespace std;
#define ll long long



ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }
ll freater(ll a,ll b){
  if(a>=b)return a;
  return b;
}

void solve(){
  int n;cin >> n;

  vector<int> arr(n);
  for(auto&x:arr)cin>>x;
  

  ll ans = 0LL;
  for(auto&deno:arr){
    ll ans_tmp = 0LL;
    for(auto&nume:arr){
      if(nume%deno==0)ans_tmp++;
    }
    ans = freater(ans_tmp,ans);
  }

  cout << n-ans << '\n';
  return;

}

int main(){
  int t;
  cin >> t;
  while(t--){
    solve();
  }
}

