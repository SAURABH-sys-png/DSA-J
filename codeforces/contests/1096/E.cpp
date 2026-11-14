#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;cin >> n;
  vector<int> arr(n);
  for(auto&x:arr)cin >> x;


  long long ans = 0LL;

  int idx_of_smallest_t_now = n-1;

  long long rihgt_now = 0LL;

  for(int i =n-1;i>=0;i--){
    if(i==n-1)continue;
    if(arr[i]>=arr[i-1]){
      rihgt_now+=(arr[i]-arr[i-1]);
      
      arr[i-1]+=(arr[i]-arr[i-1]);
    }
  }



}

int main(){
  int t;
  cin >> t;
  while(t--)solve();
  return 0;
}
