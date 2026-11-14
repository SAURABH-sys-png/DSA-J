#include <bits/stdc++.h>
using namespace std;


// [1,4,7,3]
#define ll long long
class Solution {
public:
    ll countSubarrays(vector<int>& nums, int minK, int maxK) {
      ll ans = 0LL;

      size_t st = 0;
      size_t end = 0;
      for(size_t idx = 0;idx<nums.size();idx++){
        int num = nums[idx];
        if(num>=minK && num<=maxK){
          end++;
        }
        else{
          ans+=(ll)((end-st)*(end-st+1)/2LL);
          st = idx+1;
          end = st;
        }
      }

      ans+=(ll)((end-st)*(end-st+1)/2LL);

      return ans;
    }
};©leetcode

int main(){
  return 0;
}
