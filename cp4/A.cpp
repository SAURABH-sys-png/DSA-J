#include <bits/stdc++.h>
#include <string>
#include <unordered_map>
using namespace std;

class Solution {
public:
  int findMirrorException(vector<int> &nums) {
    unordered_map<string, string> mir;
    for (auto &x : nums) {
      string k = to_string(x);
      string a = k;
      reverse(a.begin(), a.end());
      mir[k] = a;
    }
    int ans = -1;
    for (auto it = mir.begin(); it != mir.end(); ++it) {
      const string &mirror = it->second;
      const string &val = it->first;

      if (mir.find(mirror) != mir.end())
        continue;
      ans = stoi(val);
      return ans;
    }

    return ans;
  }
};

int main() {
  Solution *sol = new Solution();
  int n;
  cin >> n;
  vector<int> arr(n);
  for (auto &x : arr)
    cin >> x;
  int res = sol->findMirrorException(arr);
  cout << res;
  return 0;
}
