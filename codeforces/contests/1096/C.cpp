#include <bits/stdc++.h>
using namespace std;

void solve(){
  int n;cin >> n;
  vector<int> arr(n);
  vector<int> ans,by_3,by_2,not_any;
  for(auto&x:arr){
    cin >> x;
    if(x%6==0)ans.push_back(x);
    else if(x%2!=0 && x%3!=0)not_any.push_back(x);
    else if(x%3==0)by_3.push_back(x);
    else if(x%2==0)by_2.push_back(x);
  }
  


  if(by_3.size()>=by_2.size()){
    for(auto&x:by_2)ans.push_back(x);
    for(auto&x:not_any)ans.push_back(x);
    for(auto&x:by_3)ans.push_back(x);
  }
  else {
    for(auto&x:by_3)ans.push_back(x);
    for(auto&x:not_any)ans.push_back(x);
    for(auto&x:by_2)ans.push_back(x);
  }
  for(auto&x:ans)std::cout << x << ' ';
  
  cout<<'\n';
  return;
}

int main(){
  int t;cin >> t;
  while(t--)solve();
  return 0;
}

