#include <bits/stdc++.h>
using namespace std;
#define pb push_back
using ll = long long;
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())
const int MOD = 1'000'000'007;

/////////////////////////
// extra functions 

/////////////////////////


void solve(){
  int n,k;cin >> n >> k;
  vector<int> arr(n);
  int itr = 0;
  unordered_map<int,int> mp;

  for(auto& x : arr){cin>> x;mp[x] = itr;itr++;}
  vector<int> suf_min(n+1,0);
  
  int mini = n;
  for(int idx= n-1;idx>=0;idx--){
    suf_min[idx] = mini;
    mini = min(mini,arr[idx]);
  }

  int kth = n-k;

  int kth_largestmex = suf_min[kth];
  

  if(kth_largestmex > kth){
    cout << -1 << '\n';
    return;
  }
  int from_idx_ofmex = mp[kth_largestmex];
  int maxi= 0;
  int maxi_idx = 0;
  for(int i = 0;i<=kth;i++){
    if(arr[i]>=maxi){
      maxi_idx = i;
      maxi = arr[i];
    }
  }

  cout << from_idx_ofmex+1 << " " << maxi_idx+1 << '\n';
  return;


  
}


int main(){

  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;cin >> t;while(t--)solve();
  return 0;
}
