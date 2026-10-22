#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        long long ans =0LL;
        long long res = 0LL;


        for(auto& x : nums)x*=x;sort(nums.begin(),nums.end());
        int itr = (int)nums.size()/2;
        for(int i = 0;i<itr;i++)ans+=nums[itr];
        for(int i = itr+1;i<(int)nums.szie();i++)res+=nums[i];

        return (res-ans);
        
    }
};
