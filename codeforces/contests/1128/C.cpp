#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;
  cin >> n;
  int cnt_odd = 0;
  int cnt_even = 0;
  for(int i = 0; i < n; i++){
    int x;
    cin >> x;
    if(x&1) cnt_odd++;
    else cnt_even++;
  }

  if((cnt_odd == 1 && cnt_even == 1) || (cnt_odd == 3 && cnt_even == 0)){
    cout << "Larpity" <<'\n';
  }
  else {
    cout <<"Moggity" << '\n';
  }
}

int main(){
  int t;
  cin >> t;
  while(t--) solve();
  return 0;
}
