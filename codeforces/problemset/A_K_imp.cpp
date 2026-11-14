#include <bits/stdc++.h>
using namespace std;

void sovle(){
  int n,k;cin >> n>> k;
  vector<int> arr(n);
  for(auto&x : arr)cin >> x;
  if(n==k){cout << max(arr[0],arr[n-1]) << endl;return;}

  k  =min(k,n-k+1);
  long long ans = 0LL;
  int end = n-k+1;
  int ptr1  = k-1;
  int ptr2 = n-k;
  while(ptr1!=ptr2){
    long long ft_num = (long long)arr[ptr1];
    long long sc_num = (long long)arr[ptr2];
    if(ft_num>=sc_num){
      ans+=ft_num;
      ptr1++;
    }
    else{
      ans+=sc_num;
      ptr2--;
    }
  }

  ans+=arr[ptr1];

  for(int idx = end;idx<n;idx++){
    ans+=arr[idx];
  }

  cout << ans << '\n';
  return;

}

int main(){
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  int t;cin >> t;
  while(t--)sovle();
  return 0;
}
