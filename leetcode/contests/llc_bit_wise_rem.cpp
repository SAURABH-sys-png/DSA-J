#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    int minDeletions(vector<int>& nums) {
        int res = 0;
        for(int i = 0;i<(int)nums.size()-1;i++){
          if(num[i]==nums[i+1])res++;
        }
        return res;
    }
};©leetcode

int main(){
  return 0;
}
