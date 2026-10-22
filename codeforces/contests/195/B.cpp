#include <bits/stdc++.h>
using namespace std;



string maximal(string &s){
  int n = (int)s.size();
  string ans = "";
  for(int i = 0;i<n;i++){
    if(s[i]!=s[i+1])ans+=s[i];
  }
  ans+=s[n-1];return ans;
}
void solve(){
  string s;cin >> s;
  set<string> fq;

  for(int i = 1;i<(int)s.size()-1;i++){
    char prev = s[i-1];char nxt = s[i+1];
    if(prev==nxt){
      s[i] = (s[i]=='1') ? '0' : '1';
      string unq = maximal(s);
      fq.insert(unq);
      s[i] = (s[i]=='1') ? '0' : '1';
    }
  }

  cout << fq.size() +1 << '\n';
  return;

}

int main(){
  int t;
  cin >> t;
  while(t--){
    solve();
  }
}
