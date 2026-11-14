#include <bits/stdc++.h>
using namespace std;

void sovle(){
  int x,y,z;cin >> x >> y>>z;
  int mxio = max({x,y,z});
  string ans ="";
  if(mxio==x){
    for(int i = 0;i<x+y+z;i++)ans+='P';
  }
  else if(mxio==y){
    for(int i = 0;i<x+y+z;i++){
      ans+='R';
    }
  }
  else{
    for(int i =0;i<x+y+z;i++){
      ans+='S';
    }
  }

  cout << ans << '\n';
  return;
}

int main(){
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  int t;cin >>t;while(t--)sovle();
  return 0;
}
