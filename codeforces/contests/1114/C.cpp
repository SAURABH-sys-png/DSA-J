#include <bits/stdc++.h>
using namespace std;



int cnt_bts(string &s){
  int res = 0;
  for(int i =0;i<(int)s.size();i++){
    if(s[i]=='1')res++;
  }

  return res;
}
void solve(){
  int n;
  cin >>n;
  string s,tg;
  cin >> s>>tg;

  string odd_in ="",even_in = "",odd_tg = "",even_tg = "";


  for(int i = 0;i<(int)s.size();i++){
    if(i&1){odd_in+=s[i];odd_tg+=tg[i];}
    else{even_tg+=tg[i];even_in+=s[i];}
  }

  int s_odd = cnt_bts(odd_in);
  int s_even = cnt_bts(even_in);
  int tg_odd = cnt_bts(odd_tg);
  int tg_even = cnt_bts(even_tg);


  if(s_odd==tg_odd && s_even == tg_even){cout << "YES" << '\n';return;}
  cout << "NO" << '\n';
  return;
  

}

int main(){
  int t;
  cin >> t;
  while(t--)solve();
  return 0;
}
