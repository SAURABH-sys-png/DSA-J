#include <bits/stdc++.h>
using namespace std;


void solve(){
  int n;
  cin >> n;
  vector<int> arr(n);
  for(auto&x:arr)cin >> x;
  


  vector<long long> mini_sums(n,0);
  vector<long long> maxi_sums(n,0);
  long long sum = 0;
  long long mini = 0;
  long long maxi = 0;

  for(int i = 0;i<n-1;i++){
    long long num = (long long)arr[i];

    mini = accumulate(mini_sums.begin(),mini_sums.end());
    maxi = accumulate(maxi_sums.begin(),maxi_sums.end());
    mini = min({num,num-mini,num+mini,num-maxi,num+maxi});
    maxi = max({num,num-mini,num+mini,num-maxi,num+maxi});
    mini_sums[i] = mini;
    maxi_sums[i] = maxi;
  }
  cout << max({arr[n-1] + mini_sums[n-2],arr[n-1] - mini_sums[n-2],arr[n-1] + maxi_sums[n-2],arr[n-1]-maxi_sums[n-2],arr[n-1]}) << '\n';



    
}

int main(){
  int t;
  cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
