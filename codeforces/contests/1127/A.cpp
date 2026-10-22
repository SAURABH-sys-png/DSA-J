#include <bits/stdc++.h>
using namespace std;



void solve(){
  int n;
  cin >> n;
  vector<int> arr(n);
  for(auto&x : arr)cin >> x;



  int res = 0;
  for(int i = n-1;i>=0;i--){
    int num = arr[i];
    if(res>num){
      int diff = res-num;
      res = num-diff;
    }

    else if(res<num){
      int diff = num-res;
      res = num+diff;
    }
  }


  cout << res/2 << '\n';
}
int main(){
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
