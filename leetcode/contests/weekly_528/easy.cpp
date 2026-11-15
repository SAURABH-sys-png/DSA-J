#include <bits/stdc++.h>
#include <climits>
using namespace std;

class Solution {
public:
  int countConsistent(vector<int> &nums) {
    int n = nums.size();
    vector<int> prefand(n + 1, 0);
    int min_val = *std::min_element(nums.begin(), nums.end());
    int ans = 0;
    for (int i = 0; i < n; i++) {
      int mini = nums[i];
      int bit_til = nums[i];
      for (int j = i; j < n; j++) {
        bit_til = bit_til & nums[j];
        mini = min(mini, nums[j]);
        bit_til = bit_til & nums[j];
        if (mini == bit_til)
          ans++;
      }
    }

    return ans;
  }
};

int main() { return 0; }
