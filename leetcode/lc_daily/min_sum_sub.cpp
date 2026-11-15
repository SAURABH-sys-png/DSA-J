#include <algorithm>
#include <bits/stdc++.h>
#include <climits>
using namespace std;

class Solution {
public:
  int minimumSumSubarray(vector<int> &nums, int l, int r) {
    int n = nums.size();
    int prefSum[n + 1];
    for (int i = 0; i <= n; i++) {
      prefSum[i] = 0;
    }
    for (int i = 0; i < n; i++) {
      prefSum[i + 1] = prefSum[i] + nums[i];
    }
    int ans = INT_MAX;
    for (int i = 0; i <= n; i++) {
      for (int j = i; j <= n; j++) {
        if (j - i >= r - l) {
          int tmp = prefSum[j] - prefSum[i];
          ans = min(ans, tmp);
        }
      }
    }
    if (ans == INT_MAX)
      return -1;
    return ans;
  }
};

int main() { return 0; }
