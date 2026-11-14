#include <bits/stdc++.h>
using namespace std;
#define pb push_back
using ll = long long;
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
const int MOD = 1'000'000'007;

/////////////////////////
// extra functions 

/////////////////////////


void solve(){
  int n;cin >> n;
  string s1,s2;cin >> s1 >> s2;
  int cnt =0;

  for(char ch : s1)if(ch=='f')cnt++;
  for(char ch : s2)if(ch=='f')cnt++;

  if(cnt&1){
    cout << 1 << '\n';
  }
  else {
    cout << 0<<'\n';
  }
  return;
}


int main(){

  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;cin >> t;while(t--)solve();
  return 0;
}
