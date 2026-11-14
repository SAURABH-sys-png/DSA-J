#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;
  cin >> n;
  unordered_map<string,int> mp;
  int num = 1;
  for(int i = 0;i<n;i++){
    string x;cin >> x;
    
    if(mp.find(x)!=mp.end()){
      //exists in there
      cout << mp[x] << '\n';
      continue;
    }
    mp[x] = num;
    cout << mp[x] << '\n';
    num++;
  }

  return;


}

int main(){
  solve();
  return 0;
}
