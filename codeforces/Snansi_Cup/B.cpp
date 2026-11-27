#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;
  cin >> n;
  string a,b;
  cin >> a >> b;
  int a_str =0,b_str = 0;



  int a_ans = 0,b_ans = 0;
  for(int i = 0;i<n;i++){

    // checking for a
    //
    if(a[i] == 'A')a_str++;
    else a_str = 0;
    if(b[i] == 'A')b_str++;
    else b_str = 0;

    a_ans = max(a_ans,a_str);
    b_ans = max(b_ans,b_str);
  }

  if(a_ans == b_ans){cout << 'F' << endl;return;}
  char ans = (a_ans > b_ans) ? 'C' : 'S';
  cout << ans << endl;
  return;

}

int main(){
  int t;
  cin >> t;
  while(t--){
    solve();
  }
  return 0;
}
