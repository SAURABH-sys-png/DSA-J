#include <bits/stdc++.h>
using namespace std;
// solution
class Solution {
public:
    int minMergedInteger(vector<int>& nums) {
        vector<string> merged;
        // edge case
        int ans = INT_MAX;
        for (int i = 0; i < (int)nums.size() - 1; i+=2) {
            string s1 = to_string(nums[i]);
            string s2 = to_string(nums[i + 1]);
            string s3 = s1 + s2;

            int nm = stoi(s3);
            ans = min(nm, ans);
        }

        return ans;
    }
};

int main(){
  return 0;
}
