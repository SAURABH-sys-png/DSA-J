#include <bits/stdc++.h>
using namespace std;


#define ll long long
class Solution {
public:
    vector<ll> arr = {1,2};
    vector<ll> populate(int n){
      while(arr.back() <= n){
        arr.push_back(arr[arr.size()-1] + arr[arr.size()-2]);
      }
      return arr;
    }
    bool threeFibonacciSum(int n) {
      vector<ll> arr = populate(n);
      unordered_set<ll> s(arr.begin(),arr.end());

      for(int i = 0;i<(int)arr.size();i++){
        for(int j = i;j<(int)arr.size();j++){
          ll need = (ll)n - arr[i] - arr[j];
          if(need < 0)break;
          if(st.count(need))return 1;
        }
      }


      return 0;
    }
};




int main(){
  return 0;
}
