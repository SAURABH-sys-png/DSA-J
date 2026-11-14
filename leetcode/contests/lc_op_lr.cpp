#include <bits/stdc++.h>
using namespace std;




class Solution {
public:
  long long rev(int n) {
    string s = to_string(n);
    sort(s.begin(), s.end(), greater<char>());
    return stoll(s);
  }

  long long maximizeSum(vector<int>& nums, int k) {
    long long ans = 0;
    vector<long long> gains;

    for (int x : nums) {
      ans += x;
      gains.push_back(rev(x) - x);
    }

    sort(gains.begin(), gains.end(), greater<long long>());

    for (int i = 0; i < k && i < gains.size(); i++)ans += gains[i];
      return ans;
    }
};
