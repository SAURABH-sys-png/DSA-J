#include <bits/stdc++.h>
using namespace std;


void sovle(){
  int x,w,z;
  cin >> x >> w >> z;
  int req = 2*w-x;
  if(req >= 0 && req <= z){cout << req<<endl;return;}
  else if(req < 0){cout << 0 << endl;return;}
  else {cout << -1 << endl;return;}
  return;
}

int main(){
  int t;
  cin >> t;
  while(t--){
    sovle();
  }
  return 0;
}
