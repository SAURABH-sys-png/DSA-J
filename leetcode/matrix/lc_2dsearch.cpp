#include <bits/stdc++.h>
using namespace std;


class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        vector<int> tops(matrix.size());
        

        for(int idx =0;idx< (int)matrix.size();idx++)tops[i] = matrix[i][0];

        auto l_idx = lower_bound(tops.begin().tops.end(),target);

        if(l_idx!=tops.end()){
          return binary_search(matrix[&l_idx].begin(),matrix[&l_idx].end(),target);
        }

        return 0;
        
    }
};

int main(){
  return 0;
}
