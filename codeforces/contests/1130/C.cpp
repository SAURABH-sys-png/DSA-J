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

  ll n,x;
  cin > n >> x;
  vector<ll> arr(n);
  for(auto&x:arr){
    cin >> x;
  }


  vector<ll> nearest_diff(n,0);

  for(int i = 0;i<n;i++){
    if(i==0)nearest_diff[i] = arr[i+1]-arr[i];
    else if(i==n-1)nearest_diff[i] = arr[i]-arr[i-1];

    else{
      nearest_diff[i] =min(arr[i]-arr[i-1],arr[i+1]-arr[i]);
    }
  }


  ll maxi_diff = 0;
  for(int i = 0;i<n;i++){
    maxi_diff = max(maxi_diff,nearest_diff[i]);
  }

  ll cndidate = ceil(maxi_diff/2);


  unordered_map<ll,ll> mp;
  for(auto&x : nearest_diff){
    mp[x]++;
  }
  

  ll x_req = 0LL;

  for(auto& [key,value] : mp){
    if(ceil(x/2)>= cndidate){

    }
  }

/// to be done later
}


int main(){

  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int t;cin >> t;while(t--)solve();
  return 0;
}
