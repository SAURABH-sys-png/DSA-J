#include <bits/stdc++.h>
#include <numeric>
#include <string>
using namespace std;

class Solution {
public:
  string converted(string s) {
    int ans = 0;
    for (char &ch : s)
      ans += (ch - '0');
    return to_string(ans);
  }
  vector<string> str_sub_vec(string s, int k) {
    int itr = 0, n = ((int)s.size() + k - 1) / k;
    vector<string> ans;
    while (n--) {
      ans.push_back(converted(s.substr(itr, k)));
      itr += k;
    }

    return ans;
  }

  string vec_str(vector<string> ans) {
    string res = accumulate(ans.begin(), ans.end(), string{});
    return res;
  }
  string digitSum(string s, int k) {
    string op = s;
    string ans = "";
    while (op.size() >= 3) {
      op = vec_str(str_sub_vec(op, k));
    }
    return op;
  }
};

int main() { return 0; }
