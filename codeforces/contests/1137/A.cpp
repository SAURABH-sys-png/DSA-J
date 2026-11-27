#include <bits/stdc++.h>
using namespace std;

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;
  cin >> t;
  while(t--){
    long long x;
    cin >> x;
    if(x % 2 == 1 || x % 4 == 0) cout << "Yes\n";
    else cout << "No\n";
  }
  return 0;
}
