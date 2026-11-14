#include <bits/stdc++.h>
using namespace std;
#define ll long long


ll mex(ll st,ll end,vector<ll>&arr){
  // return me the mex of that sub array;
  vector<ll> sor;
  for(ll i = st;i<=end;i++)sor.push_back(arr[i]);
  sort(sor.begin(),sor.end());

  ll ans =0;
  for(auto&x:sor){
    if(ans==x)ans++;
  }

  return ans;
}

bool check_pali(ll st,ll end,vector<ll>&arr){
  while(st<=end){
    ll n1 = arr[st],n2 = arr[end];
    if(n1==n2){
      st++;end--;continue;
    }
    return false;
  }
  return true;
}

ll max_ll(ll a,ll b){
  return (a>=b) ? a : b;
}

vector<ll> outer_ch(ll st, ll end, vector<ll> &arr){
  ll ed = arr.size() - 1;
  while (st - 1 >= 0 && end + 1 <= ed && arr[st-1] == arr[end+1]) {
    st--; end++;
  }
  return {st, end};
}
void solve(){
  ll n;
  cin >> n;
  ll n2 = 2*n;

  vector<vector<ll>> positions(n);
  vector<ll> arr(n2);
  for(ll i =0;i<2*n;i++){
    ll x;cin >> x;
    arr[i] = x;
    positions[x].push_back(i);
  }

  ll st = positions[0][0],end = positions[0][1];
  // inner circle check
  if(check_pali(st,end,arr)){
    vector<ll> st_ed = outer_ch(st,end,arr);
    cout << mex(st_ed[0],st_ed[1],arr) << '\n';return;
  }
   
  vector<ll> st_outer = outer_ch(st,st,arr);
  ll tmp1 = mex(st_outer[0],st_outer[1],arr);
  vector<ll> end_outer = outer_ch(end,end,arr);
  ll tmp2 = mex(end_outer[0],end_outer[1],arr);

  cout << max_ll(tmp1,tmp2) << '\n';

   return;
}

int main(){
  int t;cin >> t;
  while(t--)solve();
  return 0;
}

