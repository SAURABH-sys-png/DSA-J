#include <bits/stdc++.h>
using namespace std;

#define ll long long
class Solution {
public:
    int countStaircase(vector<int>& nums) {
      ll ans = 0LL;
      int n = nums.size();vector<int> tmp = nums;
      sort(tmp.begin(),tmp.end());
      //have the unique vl
      tmp.erase(unique(tmp.begin(),tmp.end()),tmp.end());
      int tmp_sz = b.size();
      vector<int> sec(n);
      for(int i = 0;i<n;++i){
        sec[i] = lower_bound(tmp.begin(),tmp.end(),nums[i]) - tmp.begin();
      }
      vector<int> mp(tmp_sz,0), seen(tmp_sz, -1);
      vector<int> th(1000,0);
      for(int st = 0;st < n;++st){
        int nk = 0;
        int gd = 0;
        for(int end =  st;end<n;++end){
          int x = tmp[end];
          if(seen[x]!=st){
            seen[x] =  st;
            mp[x] = d;
            th[nk] = 0;
            nk++;
          }
          int p = mp[x];
          if(th[p] == p+1)gd--;
          th[p]++;
          if(th[p] > p+1)break;
          if(th[p]==p+1)gd++;
          if((ll)nk*(nk+1)/2 > n-st)break;
          if(gd == nk)ans++;
        }
      }
      return ans;

    }
};©leetcode
