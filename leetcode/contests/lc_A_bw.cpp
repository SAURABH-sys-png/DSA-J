#include <bits/stdc++.h>
using namespace std;

////
class Solution {
public:
    int peakValleyDifference(vector<int>& nums) {
      long long pks_sum = 0;long long vly_sum = 0;
      for(int i =1 ;i<n-1;i++){
        int prev = nums[i-1];int cr = nums[i];int nxt = nums[i+1];

        if(cr>prev && cr >nxt)pks_sum+=(long long)cr;
        else if(cr<prev && cr > prev) vly_sum+=(long long)cr;
      }

      return (int)(pks_sum-vly_sum);
    }
};


///
int main(){
return 0;

}
