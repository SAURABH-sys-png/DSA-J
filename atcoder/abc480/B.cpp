#include <bits/stdc++.h>
using namespace std;

using u32 = unsigned int;


bool match(string tmp,string x){
  if(tmp.size()!=x.size())return 0;
  size_t n = tmp.size();
  u32 nuts =0;
  for(size_t i = 0;i<n;i++){
    if(tmp[i]!=x[i])nuts++;
  }
  return (nuts==1);
}
int main(){

  u32 n_cand,n_ballets;
  cin >> n_cand >> n_ballets;

  vector<string> arr(n_cand);
  unordered_map<string,int> mp;
  

  vector<string> ans;
  for(auto &x : arr)cin >> x;
  ans = arr;
  sort(arr.begin(),arr.end());


  for(u32  i =0;i<n_ballets;i++){
    string tmp;cin >> tmp;
    u32 cnt = 0;
    // have a binary search over the complete arr
    if(binary_search(arr.begin(),arr.end(),tmp)){
      mp[tmp]++;
      continue;
    }
    else {
      string to = "";
      for(auto &x:arr){
        if(match(tmp,x)){
          cnt++;
          to = x;
        }
      }

      if(cnt==1)mp[to]++;
    }

  }

  for(auto &x : ans){
    std::cout << mp[x] << '\n';
  }
  return 0;
}
