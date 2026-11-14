#include <atomic>
#include <bits/stdc++.h>
#include <iterator>
#include <string>
#include <type_traits>
#include <vector>
using namespace std;

class Solution {
public:
  vector<vector<string>> findMismatchedSegments(string s1, string s2) {
    vector<vector<string>> ans;
    bool inSegment = false;

    for (int i = 0; i < (int)s1.size(); i++) {
      if (s1[i] == s2[i]) {
        inSegment = false;
      } else if (!inSegment) {
        ans.push_back({string(1, s1[i]), string(1, s2[i])});
        inSegment = true;
      } else {
        ans.back()[0] += s1[i];
        ans.back()[1] += s2[i];
      }
    }
    return ans;
  }
};

int main() { return 0; }
