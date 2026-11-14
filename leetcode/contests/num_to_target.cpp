#include <bits/stdc++.h>
#include <unordered_map>
using namespace std;

class Solution {
public:
  int countSuffix(vector<int> &nums, vector<int> &target) {
    int n = nums.size();
    int st = n - 1;
    unordered_map<int, int> mp;

    unordered_map<int, int> req_a;
    unordered_map<int, int> req_b;

    for (int i = n - 1; i > 0; i--) {
      mp[target[i]]++;
      if (target[i] > target[i - 1]) {
        st = i;
        break;
      }
    }
    int sz = 0;
    int ans = 0;
    for (int i = n - 1; i >= st; i--) {
      if (nums[i] == target[i] && sz == 0) {
        ans++;
        continue;
      } else {
        if (req_a.find(target[i]) != req_a.end() && req_a[target[i]] > 0) {
          req_a[target[i]]--;
          sz--;
        }
        if (req_a.find(target[i]) == req_a.end() || req_a[target[i]] == 0) {
          req_a[target[i]]++;
          sz++;
        }
        if (req_b.find(nums[i]) != req_b.end() && req_b[nums[i]] > 0) {
          req_b[nums[i]]--;
          sz--;
        }
        if (req_b.find(nums[i]) == req_b.end() || req_b[nums[i]] == 0) {
          req_b[nums[i]]++;
          sz++;
        }

        if (sz == 0) {
          ans++;
        }
      }
    }

    return ans;
  }
};

int main() { return 0; }
