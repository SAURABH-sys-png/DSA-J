#include <bits/stdc++.h>
using namespace std;


void solve(){
  int n,k;
  cin >> n >> k;

  map<int,int> mp;
  for(int i = 0;i<n;i++){
    int x;
    cin >> x;
    mp[x]++;
  }
  
  int mexA = 0;
  int mexB = 0;
  for(auto& [key,val] : mp){
    if(mexA)
    if(val==2*k-1){
      mexA++;
      mexB = min(key);
    }
  }


}

int main(){
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
}





