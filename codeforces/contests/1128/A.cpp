#include <bits/stdc++.h>
using namespace std;

void sovle(){
  int n;string s;
  cin >> n >> s;

  // get the first ocurrect of 1 and last occurence of one 
  // seems like that
  int cnt_one =0;
  int st_idx = n;
  int end_idx = 1;

  for(int i =0;i<n;i++){
    if(s[i]=='1'){
      cnt_one++;
      st_idx = min(st_idx,i+1);end_idx = max(end_idx,i+1);
    }
  }

  if(cnt_one>2){
    cout << end_idx-st_idx << '\n';
    return;
  }
  else if(end_idx==st_idx){
    cout << 0 << '\n';
    return;
  }

  cout << 1 << '\n';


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
