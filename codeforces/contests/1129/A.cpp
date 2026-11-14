#include <bits/stdc++.h>
using namespace std;


void solve(){
  int n,k;cin >> n >> k;
  vector<int> arr(n);
  vector<int> sorted(105,0);
  for(auto& x : arr){cin >> x;}

  for(auto&x : arr){
    sorted[x]++;
  }

  int num_fq = 0;
  for(int idx= 0;idx<105;idx++){
    if(sorted[idx]==0){
      cout << idx<<'\n';
      return;
    }
    if(sorted[idx]>=k){
      sorted[idx]-=k;
      num_fq+=(sorted[idx]);
      // adding reminag ott eh num_fq
    }else if(k-sorted[idx] <= num_fq ){
      num_fq-=(k-sorted[idx]);
    }
    else{
      cout << idx << '\n';
      return;
    }
  }
  cout << 101 << '\n';
  return;

  
}

int main(){
  int t;cin >> t;while(t--){solve();}
  return 0;
}
