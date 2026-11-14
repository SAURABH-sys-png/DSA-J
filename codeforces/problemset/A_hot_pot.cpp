#include <bits/stdc++.h>
using namespace std;

#define ull unsigned long long
void solve(){
  int n,k;cin >> n >> k;
  string s1;cin >> s1;
  
  int MOD = 2*n;
  int sc_r  = 0;int sc_b = 0;
  for(int idx = 0;idx<(int)s1.size();idx++){
    int idx_nxt = (idx+1)%(MOD);

    if(s1[idx] == '1' && s1[idx_nxt] == '0'){
      if((idx+1)&1)sc_r++;
      else sc_b++;
    }
    else if(s1[idx] == '1' && s1[idx_nxt] == '1'){
      if((idx+1)&1)sc_b++;
      else sc_r++;
    }
  }

  cout << sc_r << ' '<<sc_b << endl;
  return;
}

int main(){
  int t;cin >>t;
  while(t--){
    solve();
  }
  return 0;
}
